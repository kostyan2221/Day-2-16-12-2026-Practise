"""Контракты (интерфейсы) TaskFlow (Python)."""

from typing import List, Optional, Protocol
from .models import Priority, Task


class IStorage(Protocol):
    """Контракт хранилища задач."""

    def save_all(self, tasks: List[Task]) -> bool:
        ...

    def load_all(self) -> List[Task]:
        ...

    def find_by_id(self, task_id: int) -> Optional[Task]:
        ...


class ITaskManager(Protocol):
    """Контракт менеджера задач (CRUD)."""

    def create_task(self, title: str, priority: Priority, tags: List[str]) -> Task:
        ...

    def get_task(self, task_id: int) -> Optional[Task]:
        ...

    def list_tasks(self) -> List[Task]:
        ...

    def update_task(
        self,
        task_id: int,
        title: Optional[str] = None,
        priority: Optional[Priority] = None,
        is_done: Optional[bool] = None,
        tags: Optional[List[str]] = None,
    ) -> Optional[Task]:
        ...

    def delete_task(self, task_id: int) -> bool:
        ...

    def filter_by_priority(self, priority: Priority) -> List[Task]:
        ...

    def filter_by_status(self, is_done: bool) -> List[Task]:
        ...

    def filter_by_tag(self, tag: str) -> List[Task]:
        ...