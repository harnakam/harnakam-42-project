from collections import Counter
import heapq

from _1_2_parse import Parser
from _2_2_1_1_tree import Tree

Step = tuple[str, tuple[str, str] | None]
Schedule = list[Step]


class Algorism:
    """Space-Time A* pathfinder and resource reservation manager."""

    def __init__(self, data: Parser) -> None:
        """Initialize the pathfinder with parsed map data.

        Args:
            data: Parsed map containing hubs, connections, and drone count.
        """
        self.data = data
        self.tree = Tree(data)

        self.hubs: Counter[tuple[int, str]] = Counter()
        self.links: Counter[tuple[int, frozenset[str]]] = Counter()

        self.capacities = {
            frozenset((link.source, link.target)): link.capacity
            for link in data.connections
        }

    def paths(self, start: str, goal: str) -> list[list[str]]:
        """Enumerate simple paths from start to goal using the search tree.

        Args:
            start: Starting hub name.
            goal: Destination hub name.

        Returns:
            List of valid paths from start to goal.
        """
        root = self.tree.build(start, goal)
        return self.tree.paths(root, goal)

    def cost(self, path: list[str]) -> int:
        """Compute total movement turn cost for a sequence of hubs.

        Args:
            path: Sequence of hub names starting at the origin.

        Returns:
            Sum of turn costs for entering each hub after the start.
        """
        return sum(
            2 if self.data.hubs[name].zone == "restricted" else 1
            for name in path[1:]
        )

    def movement(self, source: str, target: str) -> Schedule:
        """Build the per-turn steps for moving between two adjacent hubs.

        Args:
            source: Origin hub name.
            target: Adjacent destination hub name.

        Returns:
            Schedule segment containing 2 steps for restricted hubs or 1 step.
        """
        link = (source, target)

        if self.data.hubs[target].zone == "restricted":
            return [
                (f"{source}-{target}", link),
                (target, link),
            ]

        return [(target, link)]

    def available(self, turn: int, step: Step) -> bool:
        """Check whether a hub and link have free capacity on a given turn.

        Args:
            turn: 1-based simulation turn number.
            step: Tuple of (position_name, optional_link_tuple).

        Returns:
            True if both hub and link capacities allow the step.
        """
        position, link = step

        if position in self.data.hubs:
            hub = self.data.hubs[position]

            if self.hubs[turn, position] >= hub.capacity:
                return False

        if link is not None:
            edge = frozenset(link)

            if self.links[turn, edge] >= self.capacities[edge]:
                return False

        return True

    def reserve(self, schedule: Schedule) -> None:
        """Reserve hub and connection capacities for a planned schedule.

        Args:
            schedule: Sequence of per-turn steps for one drone.
        """
        for turn, (position, link) in enumerate(schedule, 1):
            if position in self.data.hubs:
                self.hubs[turn, position] += 1

            if link is not None:
                self.links[turn, frozenset(link)] += 1

    def heuristic(self, goal: str) -> dict[str, int]:
        """Compute reverse Dijkstra minimum turn costs to reach the goal.

        Args:
            goal: Destination hub name.

        Returns:
            Mapping from reachable non-blocked hub to min turns to goal.
        """
        dist: dict[str, int] = {goal: 0}
        heap: list[tuple[int, str]] = [(0, goal)]

        while heap:
            cost, node = heapq.heappop(heap)
            if cost > dist[node]:
                continue

            node_hub = self.data.hubs[node]
            if node_hub.zone == "blocked":
                continue

            step_cost = 2 if node_hub.zone == "restricted" else 1

            for neighbor in self.tree.graph[node]:
                if self.data.hubs[neighbor].zone == "blocked":
                    continue
                new_cost = cost + step_cost
                if neighbor not in dist or new_cost < dist[neighbor]:
                    dist[neighbor] = new_cost
                    heapq.heappush(heap, (new_cost, neighbor))

        return dist

    def find_schedule(
        self,
        start: str,
        goal: str,
        max_turns: int,
        heuristics: dict[str, int] | None = None,
    ) -> Schedule | None:
        """Find a capacity-respecting schedule using Space-Time A*.

        Args:
            start: Starting hub name.
            goal: Destination hub name.
            max_turns: Maximum allowed turns for the schedule.
            heuristics: Optional precomputed reverse Dijkstra heuristic map.

        Returns:
            A valid Schedule reaching the goal, or None if unreachable.
        """
        h_map = heuristics if heuristics is not None else self.heuristic(goal)
        if start not in h_map:
            return None

        start_f = h_map[start]
        # Priority queue key: (f_cost, priority_penalty, turn, hub)
        open_heap: list[tuple[int, int, int, str]] = [(start_f, 0, 0, start)]
        best_prio: dict[tuple[int, str], int] = {(0, start): 0}
        parent: dict[
            tuple[int, str], tuple[tuple[int, str] | None, Schedule]
        ] = {(0, start): (None, [])}

        while open_heap:
            f_cost, prio, turn, hub = heapq.heappop(open_heap)

            if hub == goal:
                chunks: list[Schedule] = []
                cur: tuple[int, str] | None = (turn, hub)
                while cur is not None:
                    prev, steps = parent[cur]
                    if steps:
                        chunks.append(steps)
                    cur = prev
                schedule: Schedule = []
                for chunk in reversed(chunks):
                    schedule.extend(chunk)
                return schedule

            if prio > best_prio.get((turn, hub), 0):
                continue

            if f_cost > max_turns:
                continue

            # 1. Move to adjacent hubs
            for neighbor in self.tree.graph[hub]:
                neighbor_hub = self.data.hubs[neighbor]
                if neighbor_hub.zone == "blocked" or neighbor not in h_map:
                    continue

                moves = self.movement(hub, neighbor)
                arrival = turn + len(moves)
                if arrival > max_turns:
                    continue

                if arrival + h_map[neighbor] > max_turns:
                    continue

                if not all(
                    self.available(turn + i, step)
                    for i, step in enumerate(moves, 1)
                ):
                    continue

                delta = -1 if neighbor_hub.zone == "priority" else 0
                new_prio = prio + delta
                next_state = (arrival, neighbor)
                if (
                    next_state not in best_prio
                    or new_prio < best_prio[next_state]
                ):
                    best_prio[next_state] = new_prio
                    parent[next_state] = ((turn, hub), moves)
                    heapq.heappush(
                        open_heap,
                        (
                            arrival + h_map[neighbor],
                            new_prio,
                            arrival,
                            neighbor,
                        ),
                    )

            # 2. Wait at current hub
            if turn + 1 <= max_turns and turn + 1 + h_map[hub] <= max_turns:
                wait_step: Step = (hub, None)
                if self.available(turn + 1, wait_step):
                    next_state = (turn + 1, hub)
                    if (
                        next_state not in best_prio
                        or prio < best_prio[next_state]
                    ):
                        best_prio[next_state] = prio
                        parent[next_state] = ((turn, hub), [wait_step])
                        heapq.heappush(
                            open_heap,
                            (turn + 1 + h_map[hub], prio, turn + 1, hub),
                        )

        return None

    def plan(
        self,
        path: list[str],
        limit: int,
    ) -> Schedule | None:
        """Schedule a single drone along a fixed path within a turn limit.

        Args:
            path: Fixed list of hub names from start to goal.
            limit: Maximum allowed turn number.

        Returns:
            Valid Schedule for the fixed path, or None if impossible.
        """
        states: dict[tuple[int, int], Schedule] = {(0, 0): []}

        for turn in range(limit + 1):
            for index in range(len(path)):
                history = states.get((turn, index))

                if history is None:
                    continue

                if index == len(path) - 1:
                    return history

                moves = self.movement(
                    path[index],
                    path[index + 1],
                )

                arrival = turn + len(moves)

                if arrival <= limit and all(
                    self.available(turn + i, step)
                    for i, step in enumerate(moves, 1)
                ):
                    states.setdefault(
                        (arrival, index + 1),
                        history + moves,
                    )

                wait: Step = (path[index], None)

                if turn < limit and self.available(turn + 1, wait):
                    states.setdefault(
                        (turn + 1, index),
                        history + [wait],
                    )

        return None
