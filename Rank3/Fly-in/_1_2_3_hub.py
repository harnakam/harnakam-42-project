class Hub:
    def __init__(self, text: str) -> None:
        body, _, meta = text.partition("[")
        name, x, y = body.split()

        metadata = dict(
            item.split("=", 1)
            for item in meta.rstrip("]").split()
        )

        self.name = name
        self.x = int(x)
        self.y = int(y)
        self.zone = metadata.get("zone", "normal")
        self.color = metadata.get("color", "none")
        self.capacity: int | float = int(
            metadata.get("max_drones", "1")
        )