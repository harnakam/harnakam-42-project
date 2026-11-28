import argparse
import sys

from _0_setup import check_package
from _1_load import Loader
from _2_simulation import Simulation
from _3_output import Output
from _4_display import Display


def setup() -> None:
    """Verify that required runtime packages are installed.

    Raises:
        RuntimeError: If a required dependency is missing.
    """
    for package in (
        "pydantic",
        "tomllib" if sys.version_info >= (3, 11) else "tomli",
        "nicegui",
    ):
        status = check_package(package)
        if status.startswith("[NG]"):
            raise RuntimeError(status)


def parse_args() -> argparse.Namespace:
    """Parse optional CLI arguments for map path and display mode.

    Returns:
        Parsed command-line arguments namespace.
    """
    parser = argparse.ArgumentParser(
        description="Fly-in drone pathfinding and simulation.",
    )
    parser.add_argument(
        "map_path",
        nargs="?",
        default=None,
        help="Optional path to a map file overriding config.toml.",
    )
    parser.add_argument(
        "--display",
        default=None,
        help="Display mode override (auto, terminal, gui, none).",
    )
    return parser.parse_args()


def loader(map_path: str | None = None) -> Loader:
    """Load configuration and parse the target map file.

    Args:
        map_path: Optional map file path overriding config.toml.

    Returns:
        Loaded Loader instance containing config and parsed map data.
    """
    data = Loader()
    if map_path is not None:
        data.config.simulation.map = map_path
    data.load()
    return data


def main() -> None:
    """Run the Fly-in drone simulation pipeline end to end."""
    try:
        args = parse_args()
        setup()
        data = loader(args.map_path)

        simulation = Simulation(data.parser)
        simulation.run()

        output = Output(simulation)
        output.render()

        display_mode = (
            args.display
            if args.display is not None
            else data.config.display.mode
        )
        display = Display(data.parser, simulation, display_mode)
        display.render()
    except Exception as exc:
        print(f"Error: {exc}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
