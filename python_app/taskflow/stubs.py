"""Заглушки сервисов TaskFlow (Python)."""

from typing import List, Optional
from .models import Priority, Task


class InMemoryStorageStub:
    """Заглушка хранилища (в памяти)."""

    def __init__(self) -> None:
        self._tasks: List[Task] = []

    def save_all(self, tasks: List[Task]) -> bool:
        self._tasks = list(tasks)
        return True

    def load_all(self) -> List[Task]:
        return list(self._tasks)

    def find_by_id(self, task_id: int) -> Optional[Task]:
        for task in self._tasks:
            if task.id == task_id:
                return task
        return None


class TaskManagerStub:
    """Заглушка менеджера задач: возвращает фиктивные данные."""

    def __init__(self, storage: InMemoryStorageStub) -> None:
        self._storage = storage

    def create_task(self, title: str, priority: Priority,
                    tags: Optional[List[str]] = None) -> Task:
        return Task(id=1, title=title, priority=priority, tags=tags or [])

    def get_task(self, task_id: int) -> Optional[Task]:
        return self._storage.find_by_id(task_id)

    def list_tasks(self) -> List[Task]:
        return self._storage.load_all()

    def update_task(self, task_id: int, title: Optional[str] = None,
                    priority: Optional[Priority] = None,
                    is_done: Optional[bool] = None,
                    tags: Optional[List[str]] = None) -> Optional[Task]:
        return self._storage.find_by_id(task_id)

    def delete_task(self, task_id: int) -> bool:
        return False

    def filter_by_priority(self, priority: Priority) -> List[Task]:
        return []

    def filter_by_status(self, is_done: bool) -> List[Task]:
        return []

    def filter_by_tag(self, tag: str) -> List[Task]:
        return []