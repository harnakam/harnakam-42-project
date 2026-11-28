from typing import Literal

from pydantic import (
    BaseModel,
    ConfigDict,
    Field,
    ValidationError,
)
try:
    import tomllib
except ModuleNotFoundError:
    import tomli as tomllib


class ParserConfig(BaseModel):
    mode: Literal["strict", "normal"] = "strict"


class DefaultsConfig(BaseModel):
    capacity: int = Field(default=1, ge=1)
    link_capacity: int = Field(default=1, ge=1)
    normal_cost: int = Field(default=1, ge=1)
    restricted_cost: int = Field(default=2, ge=1)
    priority_cost: int = Field(default=1, ge=1)
    color: str = Field(default="none", min_length=1)


class SimulationConfig(BaseModel):
    map: str
    algorithm: str = "dijkstra"


class DisplayConfig(BaseModel):
    mode: str = "mlx"


class Config(BaseModel):
    model_config = ConfigDict(strict=True, extra="forbid")

    parser: ParserConfig
    defaults: DefaultsConfig
    simulation: SimulationConfig
    display: DisplayConfig

    @classmethod
    def load(cls, path: str = "config.toml") -> "Config":
        with open(path, "rb") as f:
            return cls.model_validate(tomllib.load(f))
