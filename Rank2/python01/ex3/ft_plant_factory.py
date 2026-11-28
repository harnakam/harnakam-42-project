#!/usr/bin/env python3
class Plant:
    def __init__(self, name: str, height: float, age_days: int) -> None:
        self.name = name
        self.height = height
        self.age_days = age_days

    def grow(self, amount: float = 0.8) -> None:
        self.height = round(self.height + amount, 1)

    def age(self, days: int = 1) -> None:
        self.age_days += days

    def show(self) -> None:
        print(f"{self.name}: {self.height:.1f}cm, {self.age_days} days old")


def create_plants() -> list[Plant]:
    return [
        Plant("Rose", 25.0, 30),
        Plant("Oak", 200.0, 365),
        Plant("Cactus", 5.0, 90),
        Plant("Sunflower", 80.0, 45),
        Plant("Fern", 15.0, 120),
    ]


def main() -> None:
    print("=== Plant Factory Output ===\n")
    for plant in create_plants():
        print("Created: ", end="")
        plant.show()


if __name__ == "__main__":
    main()
