import importlib


def check_package(name: str) -> str:
    try:
        module = importlib.import_module(name)
        version = getattr(module, "__version__", "")
        return f"[OK] {name} {version}".rstrip()
    except ImportError:
        return f"[MISSING] {name}"
