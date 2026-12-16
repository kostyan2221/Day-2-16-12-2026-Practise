"""Менеджер задач TaskFlow (Python). Без ввода-вывода."""

from typing import Dict, List, Optional, Tuple

from .models import Priority, Status, Task
from .validator import validate_task_data


class TaskManager:
    """Управляет коллекцией задач в памяти."""

    def __init__(self) -> None:
        self._tasks: Dict[int, Task] = {}
        self._next_id: int = 1

    def add_task(self, title: str, priority: int,
                 tags: Optional[List[str]] = None) -> Tuple[bool, str, Optional[Task]]:
        tags = tags or []
        ok, msg = validate_task_data(title, priority, tags)
        if not ok:
            return False, msg, None

        task = Task(
            id=self._next_id,
            title=title.strip(),
            priority=Priority(priority),
            tags=list(tags),
        )
        self._tasks[task.id] = task
        self._next_id += 1
        return True, "Задача добавлена", task

    def complete_task(self, task_id: int) -> Tuple[bool, str]:
        task = self._tasks.get(task_id)
        if task is None:
            return False, f"Задача с id={task_id} не найдена"
        task.is_done = True
        task.status = Status.DONE
        return True, "Задача выполнена"

    def delete_task(self, task_id: int) -> Tuple[bool, str]:
        if task_id not in self._tasks:
            return False, f"Задача с id={task_id} не найдена"
        del self._tasks[task_id]
        return True, "Задача удалена"

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks.values())

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks.values() if int(t.priority) == priority]

    def get_by_id(self, task_id: int) -> Optional[Task]:
        return self._tasks.get(task_id)

    # --- Домашнее задание (поиск по подстроке + статистика) ---

    def search_by_title(self, query: str) -> List[Task]:
        q = query.lower()
        return [t for t in self._tasks.values() if q in t.title.lower()]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks.values() if t.is_done)
        return {"total": total, "done": done, "remaining": total - done}