from _1_2_3_hub import Hub


class EndHub(Hub):
    def __init__(self, text: str) -> None:
        super().__init__(text)
        self.capacity = float("inf")
