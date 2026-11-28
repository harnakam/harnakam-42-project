from _2_simulation import Simulation


class Output:
    """Formats and prints simulation turns according to subject VII.5."""

    def __init__(self, simulation: Simulation) -> None:
        """Initialize the output formatter for a completed simulation.

        Args:
            simulation: Simulation instance containing turn-by-turn moves.
        """
        self.simulation = simulation

    def format_turn(self, moves: list[tuple[int, str]]) -> str:
        """Format a single turn's drone movements as space-separated tokens.

        Args:
            moves: List of (drone_id, target_name) pairs for one turn.

        Returns:
            Formatted turn string such as ``D1-roof1 D2-corridorA``.
        """
        return " ".join(
            f"D{drone_id}-{target}" for drone_id, target in moves
        )

    def format_all(self) -> list[str]:
        """Format all non-empty simulation turns as output lines.

        Returns:
            List of formatted turn strings.
        """
        return [
            self.format_turn(moves)
            for moves in self.simulation.turns
            if moves
        ]

    def render(self) -> None:
        """Print all formatted simulation turns to standard output."""
        for line in self.format_all():
            print(line)
