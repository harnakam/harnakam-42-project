from __future__ import annotations

from _1_2_parse import Parser


class Node:
    """Represents a node in a path search tree."""

    def __init__(
        self,
        hub: str,
        cost: int = 0,
        parent: Node | None = None,
    ) -> None:
        """Initialize a tree node.

        Args:
            hub: Name of the hub represented by this node.
            cost: Cumulative movement cost from the root.
            parent: Optional parent node in the search tree.
        """
        self.hub = hub
        self.cost = cost
        self.parent = parent
        self.children: list[Node] = []

    def path(self) -> list[str]:
        """Reconstruct the hub path from the root to this node.

        Returns:
            List of hub names in traversal order.
        """
        nodes: list[str] = []
        current: Node | None = self

        while current is not None:
            nodes.append(current.hub)
            current = current.parent

        return nodes[::-1]


class Tree:
    """Adjacency graph and helper tree builder for hub networks."""

    def __init__(self, data: Parser) -> None:
        """Initialize the adjacency graph from parsed map data.

        Args:
            data: Parsed map containing hubs and bidirectional connections.
        """
        self.data = data
        self.graph: dict[str, list[str]] = {name: [] for name in data.hubs}

        for link in data.connections:
            self.graph[link.source].append(link.target)
            self.graph[link.target].append(link.source)

    def build(self, start: str, goal: str) -> Node:
        """Build a search tree of all simple paths from start to goal.

        Args:
            start: Starting hub name.
            goal: Destination hub name.

        Returns:
            Root node of the expanded path tree.
        """
        root = Node(start)
        self.expand(root, goal)
        return root

    def expand(self, node: Node, goal: str) -> bool:
        """Recursively expand non-blocked simple paths toward the goal.

        Args:
            node: Current tree node to expand.
            goal: Destination hub name.

        Returns:
            True if at least one child reaches the goal.
        """
        if node.hub == goal:
            return True

        visited = set(node.path())

        for name in self.graph[node.hub]:
            hub = self.data.hubs[name]

            if name in visited or hub.zone == "blocked":
                continue

            cost = 2 if hub.zone == "restricted" else 1

            child = Node(
                name,
                node.cost + cost,
                node,
            )

            if self.expand(child, goal):
                node.children.append(child)

        return bool(node.children)

    def paths(self, node: Node, goal: str) -> list[list[str]]:
        """Collect all complete paths reaching the goal from a tree node.

        Args:
            node: Current tree node.
            goal: Destination hub name.

        Returns:
            List of hub-name sequences from start to goal.
        """
        if node.hub == goal:
            return [node.path()]

        result: list[list[str]] = []

        for child in node.children:
            result.extend(self.paths(child, goal))

        return result

    def wait(self, node: Node) -> Node:
        """Create a child node representing waiting one turn at the same hub.

        Args:
            node: Current tree node.

        Returns:
            New node at the same hub with cost incremented by 1.
        """
        return Node(node.hub, node.cost + 1, node)
