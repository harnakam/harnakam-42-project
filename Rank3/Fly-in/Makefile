export PATH := $(HOME)/.local/bin:$(PATH)

UV          := uv
PYTHON      := 3.10
MAIN        := main.py
ARGS        ?=
DISPLAY_MODE ?= gui
LIB         := lib

export UV_CACHE_DIR := $(abspath $(LIB)/.cache)
export UV_PYTHON_INSTALL_DIR := $(abspath $(LIB)/python)
export UV_PROJECT_ENVIRONMENT := $(abspath $(LIB)/.venv)

MYPY_FLAGS  := --warn-return-any \
               --warn-unused-ignores \
               --ignore-missing-imports \
               --disallow-untyped-defs \
               --check-untyped-defs

install:
	@$(UV) --version >/dev/null 2>&1 || \
		curl -LsSf https://astral.sh/uv/install.sh | sh
	@mkdir -p $(LIB)
	@rm -f $(LIB)/uv.lock
	@test -f $(LIB)/pyproject.toml || \
		$(UV) init --bare --python $(PYTHON) $(LIB)
	$(UV) add --project $(LIB) pydantic
	$(UV) add --project $(LIB) nicegui
	$(UV) add --project $(LIB) 'tomli; python_version < "3.11"'
	$(UV) add --project $(LIB) --dev flake8 mypy

run:
	$(UV) run --project $(LIB) python $(MAIN) --display $(DISPLAY_MODE) $(ARGS)

debug:
	$(UV) run --project $(LIB) python -m pdb $(MAIN) $(ARGS)

clean:
	rm -rf __pycache__ .mypy_cache .pytest_cache .ruff_cache

fclean: clean
	rm -rf $(LIB)

re: fclean
	$(MAKE) install

lint:
	$(UV) run --project $(LIB) flake8 . --extend-exclude=$(LIB)
	$(UV) run --project $(LIB) mypy . --exclude '$(LIB)/' $(MYPY_FLAGS)

lint-strict:
	$(UV) run --project $(LIB) flake8 . --extend-exclude=$(LIB)
	$(UV) run --project $(LIB) mypy . --exclude '$(LIB)/' --strict

.PHONY: install run debug clean fclean re lint lint-strict