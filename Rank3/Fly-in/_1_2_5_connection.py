class Connection:
    def __init__(self, text: str) -> None:
        body, _, meta = text.partition("[")
        self.source, self.target = body.strip().split("-")

        metadata = dict(
            item.split("=", 1)
            for item in meta.rstrip("]").split()
        )

        self.capacity = int(
            metadata.get("max_link_capacity", "1")
        )