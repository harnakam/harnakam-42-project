from _1_2_parse import Parser
from _2_1_drone import Drone
from _2_2_1_algorism import Algorism, Schedule


class Solver:
    """Coordinates multi-drone path scheduling using Space-Time A*."""

    def __init__(self, data: Parser) -> None:
        """Initialize the solver for a parsed hub network.

        Args:
            data: Parsed map data containing hubs, connections, and drones.

        Raises:
            ValueError: If either start_hub or end_hub is missing.
        """
        self.data = data
        self.algorism = Algorism(data)

        if data.start is None or data.end is None:
            raise ValueError("Missing start or goal")

        self.start = data.start.name
        self.goal = data.end.name

        self.drones = [Drone(i + 1, self.start) for i in range(data.nb_drones)]
        self.schedules: dict[int, Schedule] = {}

    def solve(self) -> dict[int, Schedule]:
        """Compute conflict-free schedules for all drones.

        Returns:
            Mapping from drone ID to its per-turn Schedule.

        Raises:
            ValueError: If no path exists from start to goal or scheduling
                fails.
        """
        self.algorism.hubs.clear()
        self.algorism.links.clear()

        heuristics = self.algorism.heuristic(self.goal)
        if self.start not in heuristics:
            raise ValueError("No available path")

        shortest_cost = heuristics[self.start]
        max_turns = shortest_cost + self.data.nb_drones * 4 + 100

        result: dict[int, Schedule] = {}
        for drone in self.drones:
            schedule = self.algorism.find_schedule(
                self.start,
                self.goal,
                max_turns,
                heuristics,
            )
            if schedule is None:
                raise ValueError(
                    f"Could not find valid schedule for D{drone.id} "
                    f"within {max_turns} turns"
                )
            result[drone.id] = schedule
            self.algorism.reserve(schedule)

        self.schedules = result
        return self.schedules

    def turns(self, schedules: dict[int, Schedule]) -> int:
        """Return the total number of turns across all drone schedules.

        Args:
            schedules: Mapping from drone ID to its Schedule.

        Returns:
            Maximum schedule length, or 0 if empty.
        """
        return max(
            (len(schedule) for schedule in schedules.values()),
            default=0,
        )
