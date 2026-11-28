from _1_1_config import Config
from _1_2_parse import Parser


class Loader:
    def __init__(self) -> None:
        self.config = Config.load()
        self.parser = Parser()

    def load(self) -> None:
        self.parser.load(self.config.simulation.map)
