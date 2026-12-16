"""Менеджер задач TaskFlow (Python) с хранилищем и логгером."""

from typing import Dict, List, Optional

from .exceptions import TaskNotFoundError
from .logger import Logger
from .models import Priority, Status, Task
from .validator import validate_task_data


class TaskManager:
    def __init__(self, storage=None, logger: Optional[Logger] = None) -> None:
        self._storage = storage
        self._tasks: Dict[int, Task] = {}
        self._logger = logger or Logger()

        if storage is not None:
            loaded = storage.load_all()
            self._tasks = {t.id: t for t in loaded}
            self._next_id = (max(self._tasks.keys(), default=0) + 1)
        else:
            self._next_id = 1

    def _save(self) -> None:
        if self._storage is not None:
            self._storage.save_all(list(self._tasks.values()))

    def add_task(self, title: str, priority: int,
                 tags: Optional[List[str]] = None) -> Task:
        tags = tags or []
        try:
            validate_task_data(title, priority, tags)
        except Exception as e:
            self._logger.warning(f"Отклонено добавление: {e}")
            raise
        task = Task(id=self._next_id, title=title.strip(),
                    priority=Priority(priority), tags=list(tags))
        self._tasks[task.id] = task
        self._next_id += 1
        self._save()
        self._logger.info(f"Создана задача id={task.id} '{task.title}'")
        return task

    def complete_task(self, task_id: int) -> None:
        t = self._tasks.get(task_id)
        if t is None:
            self._logger.warning(f"Не найдена задача id={task_id}")
            raise TaskNotFoundError(f"Задача с id={task_id} не найдена")
        t.is_done = True
        t.status = Status.DONE
        self._save()
        self._logger.info(f"Задача id={task_id} выполнена")

    def delete_task(self, task_id: int) -> None:
        if task_id not in self._tasks:
            self._logger.warning(f"Не найдена задача id={task_id}")
            raise TaskNotFoundError(f"Задача с id={task_id} не найдена")
        del self._tasks[task_id]
        self._save()
        self._logger.info(f"Задача id={task_id} удалена")

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks.values())

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks.values() if int(t.priority) == priority]

    def get_by_id(self, task_id: int) -> Optional[Task]:
        return self._tasks.get(task_id)

    def search_by_title(self, query: str) -> List[Task]:
        q = query.lower()
        return [t for t in self._tasks.values() if q in t.title.lower()]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks.values() if t.is_done)
        return {"total": total, "done": done, "remaining": total - done}
