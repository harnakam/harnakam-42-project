#!/usr/bin/env python3
class Plant:
    class Stats:
        def __init__(self) -> None:
            self._grow_calls = 0
            self._age_calls = 0
            self._show_calls = 0

        def count_grow(self) -> None:
            self._grow_calls += 1

        def count_age(self) -> None:
            self._age_calls += 1

        def count_show(self) -> None:
            self._show_calls += 1

        def display(self) -> None:
            print(
                f"  Stats: {self._grow_calls} grow, "
                f"{self._age_calls} age, {self._show_calls} show"
            )

    def __init__(self, name: str, height: float, age_days: int) -> None:
        self.name = name
        self._height = 0.0
        self._age_days = 0
        self._stats = self.Stats()
        self.set_height(height)
        self.set_age(age_days)

    def set_height(self, height: float) -> bool:
        if height < 0:
            print(f"{self.name}: Error, height can't be negative")
            return False
        self._height = height
        return True

    def set_age(self, age_days: int) -> bool:
        if age_days < 0:
            print(f"{self.name}: Error, age can't be negative")
            return False
        self._age_days = age_days
        return True

    def get_height(self) -> float:
        return self._height

    def get_age(self) -> int:
        return self._age_days

    @staticmethod
    def is_older_than_year(age_days: int) -> bool:
        return age_days > 365

    @classmethod
    def unknown(cls) -> "Plant":
        return cls("Unknown plant", 0.0, 0)

    def grow(self, amount: float = 8.0) -> None:
        self._stats.count_grow()
        self.set_height(round(self._height + amount, 1))

    def age(self, days: int = 1) -> None:
        self._stats.count_age()
        self.set_age(self._age_days + days)

    def show(self) -> None:
        self._stats.count_show()
        print(
            f"  {self.name}: {self._height:.1f}cm, "
            f"{self._age_days} days old"
        )

    def display_stats(self) -> None:
        self._stats.display()


class Flower(Plant):
    def __init__(
        self, name: str, height: float, age_days: int, color: str
    ) -> None:
        super().__init__(name, height, age_days)
        self.color = color
        self.has_bloomed = False

    def bloom(self) -> None:
        self.has_bloomed = True

    def show(self) -> None:
        super().show()
        print(f"  Color: {self.color.capitalize()}")
        if self.has_bloomed:
            print("  Status: Blooming")
        else:
            print("  Status: Not bloomed")


class Tree(Plant):
    class Stats(Plant.Stats):
        def __init__(self) -> None:
            super().__init__()
            self._shade_calls = 0

        def count_shade(self) -> None:
            self._shade_calls += 1

        def display(self) -> None:
            super().display()
            print(f"  Shade calls: {self._shade_calls}")

    _stats: Stats

    def __init__(
        self,
        name: str,
        height: float,
        age_days: int,
        trunk_diameter: float,
    ) -> None:
        super().__init__(name, height, age_days)
        self.trunk_diameter = trunk_diameter

    def produce_shade(self) -> None:
        self._stats.count_shade()
        print(
            f"  Shade: {self.get_height():.1f}cm × "
            f"{self.trunk_diameter:.1f}cm"
        )

    def show(self) -> None:
        super().show()
        print(f"  Trunk diameter: {self.trunk_diameter:.1f}cm")


class Vegetable(Plant):
    def __init__(
        self,
        name: str,
        height: float,
        age_days: int,
        harvest_season: str,
    ) -> None:
        super().__init__(name, height, age_days)
        self.harvest_season = harvest_season
        self.nutritional_value = 0

    def grow(self, amount: float = 2.1) -> None:
        super().grow(amount)
        self.nutritional_value += 1

    def age(self, days: int = 1) -> None:
        super().age(days)
        self.nutritional_value += 1

    def show(self) -> None:
        super().show()
        print(f"  Harvest season: {self.harvest_season}")
        print(f"  Nutritional value: {self.nutritional_value}")


class Seed(Flower):
    def __init__(
        self, name: str, height: float, age_days: int, color: str
    ) -> None:
        super().__init__(name, height, age_days, color)
        self.seeds = 0

    def bloom(self) -> None:
        super().bloom()
        self.seeds = 42

    def show(self) -> None:
        super().show()
        print(f"  Seeds: {self.seeds}")


def display_statistics(plant: Plant) -> None:
    print(f"\n  Statistics for {plant.name}:")
    plant.display_stats()


def main() -> None:
    print("=== Garden Analytics ===")
    print("\n[Age Check]")
    print(
        "  Is 30 days more than a year? -> "
        f"{Plant.is_older_than_year(30)}"
    )
    print(
        "  Is 400 days more than a year? -> "
        f"{Plant.is_older_than_year(400)}"
    )
    rose = Flower("Rose", 15.0, 10, "red")
    print("\n[Flower]")
    rose.show()
    display_statistics(rose)
    print("\n  > Grow and bloom\n")
    rose.grow()
    rose.bloom()
    rose.show()
    display_statistics(rose)
    oak = Tree("Oak", 200.0, 365, 5.0)
    print("\n[Tree]")
    oak.show()
    display_statistics(oak)
    print("\n  > Produce shade")
    oak.produce_shade()
    display_statistics(oak)
    sunflower = Seed("Sunflower", 80.0, 45, "yellow")
    print("\n[Seed]")
    sunflower.show()
    print("\n  > Grow, age and bloom\n")
    sunflower.grow(30.0)
    sunflower.age(20)
    sunflower.bloom()
    sunflower.show()
    display_statistics(sunflower)
    anonymous = Plant.unknown()
    print("\n[Anonymous]")
    anonymous.show()
    display_statistics(anonymous)


if __name__ == "__main__":
    main()
