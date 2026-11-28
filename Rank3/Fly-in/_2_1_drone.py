from typing import Literal


class Drone:
    """Represents a drone navigating through the hub network."""

    def __init__(self, id: int, start: str) -> None:
        """Initialize a drone at the starting hub.

        Args:
            id: Unique numeric identifier for the drone.
            start: Name of the starting hub.
        """
        self.id = id
        self.position = start
        self.path: list[str] = []
        self.state: Literal["hub", "connection", "finished"] = "hub"
        self.remaining_turns = 0
        self.turn = 0

    def move(self, position: str) -> None:
        """Advance the drone to a new position and increment its turn count.

        Args:
            position: Name of the hub or connection the drone moved into.
        """
        self.position = position
        self.turn += 1

    def wait(self) -> None:
        """Keep the drone at its current position for one turn."""
        self.turn += 1
