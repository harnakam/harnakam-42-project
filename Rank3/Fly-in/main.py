from _0_setup import check_package
from _1_load import Loader


def setup() -> None:
    for package in ("pydantic", "tomllib", "mlx"):
        print(check_package(package))


def loader() -> Loader:
    data = Loader()
    data.load()
    return data


def main() -> None:
    setup()
    data = loader()


if __name__ == "__main__":
    main()