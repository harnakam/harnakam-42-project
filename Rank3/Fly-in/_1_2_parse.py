from _1_2_1_nb_drones import NbDrones
from _1_2_2_start_hub import StartHub
from _1_2_3_hub import Hub
from _1_2_4_end_hub import EndHub
from _1_2_5_connection import Connection


class Parser:
    def __init__(self) -> None:
        self.nb_drones = 0
        self.start: StartHub | None = None
        self.end: EndHub | None = None
        self.hubs: dict[str, Hub] = {}
        self.connections: list[Connection] = []

    def load(self, path: str) -> None:
        with open(path, encoding="utf-8") as f:
            for raw in f:
                line = raw.split("#", 1)[0].strip()

                if not line:
                    continue

                kind, text = line.split(":", 1)
                self.parse(kind, text.strip())

    def parse(self, kind: str, text: str) -> None:
        match kind:
            case "nb_drones":
                self.nb_drones = NbDrones(text).count

            case "start_hub":
                self.start = StartHub(text)
                self.hubs[self.start.name] = self.start

            case "end_hub":
                self.end = EndHub(text)
                self.hubs[self.end.name] = self.end

            case "hub":
                hub = Hub(text)
                self.hubs[hub.name] = hub

            case "connection":
                self.connections.append(Connection(text))
