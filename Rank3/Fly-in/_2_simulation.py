from _1_2_parse import Parser
from _2_1_drone import Drone
from _2_2_1_algorism import Schedule
from _2_2_solve import Solver


class Simulation:
    """Executes the scheduled drone movements turn by turn."""

    def __init__(self, data: Parser) -> None:
        """Initialize the simulation engine from parsed map data.

        Args:
            data: Parsed map containing hubs, connections, and drone count.
        """
        self.data = data
        self.solver = Solver(data)
        self.drones: list[Drone] = self.solver.drones
        self.schedules: dict[int, Schedule] = {}
        self.turns: list[list[tuple[int, str]]] = []
        self.snapshots: list[dict[int, str]] = []

    def run(self) -> list[list[tuple[int, str]]]:
        """Solve schedules and simulate each turn until all drones arrive.

        Returns:
            List of turns, each containing (drone_id, target_name) moves.
        """
        self.schedules = self.solver.solve()
        total = self.solver.turns(self.schedules)

        self.turns = []
        self.snapshots = [{drone.id: drone.position for drone in self.drones}]

        for turn in range(1, total + 1):
            turn_moves: list[tuple[int, str]] = []

            for drone in self.drones:
                schedule = self.schedules[drone.id]
                if turn > len(schedule):
                    continue

                position, link = schedule[turn - 1]
                if position == drone.position:
                    drone.wait()
                    continue

                drone.move(position)
                if link is not None and position not in self.data.hubs:
                    drone.state = "connection"
                elif position == self.solver.goal:
                    drone.state = "finished"
                else:
                    drone.state = "hub"

                turn_moves.append((drone.id, position))

            self.turns.append(turn_moves)
            self.snapshots.append(
                {drone.id: drone.position for drone in self.drones}
            )

        return self.turns

    def total_turns(self) -> int:
        """Return the total number of simulation turns executed.

        Returns:
            Total turn count.
        """
        return len(self.turns)

    def total_moves(self) -> int:
        """Return the total number of movement actions across all turns.

        Returns:
            Sum of non-waiting drone movements.
        """
        return sum(len(moves) for moves in self.turns)

    def average_turns(self) -> float:
        """Return the average number of turns taken per drone.

        Returns:
            Mean turn count across all drones, or 0.0 if there are no drones.
        """
        if not self.drones:
            return 0.0
        return sum(drone.turn for drone in self.drones) / len(self.drones)
