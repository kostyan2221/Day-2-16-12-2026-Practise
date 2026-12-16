"""Фейковое хранилище для unit-тестов (Python)."""

from typing import List

from taskflow.exceptions import StorageError
from taskflow.models import Task


class FakeStorage:
    def __init__(self, fail_on_save: bool = False) -> None:
        self.data: List[Task] = []
        self.fail_on_save = fail_on_save
        self.save_calls = 0

    def save_all(self, tasks: List[Task]) -> bool:
        self.save_calls += 1
        if self.fail_on_save:
            raise StorageError("Disk full (simulated)")
        self.data = list(tasks)
        return True

    def load_all(self) -> List[Task]:
        return list(self.data)

    def find_by_id(self, task_id: int):
        for t in self.data:
            if t.id == task_id:
                return t
        return None
