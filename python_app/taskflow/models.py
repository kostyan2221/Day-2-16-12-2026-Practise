"""Модели данных TaskFlow (Python)."""

from dataclasses import dataclass, field
from enum import IntEnum
from typing import List


class Priority(IntEnum):
    """Уровни приоритета задачи."""
    LOW = 1
    MEDIUM = 2
    HIGH = 3
    CRITICAL = 4


class Status(IntEnum):
    """Статусы задачи."""
    TODO = 0
    IN_PROGRESS = 1
    DONE = 2


@dataclass
class Task:
    """Сущность задачи."""
    id: int
    title: str
    priority: Priority = Priority.MEDIUM
    is_done: bool = False
    status: Status = Status.TODO
    tags: List[str] = field(default_factory=list)