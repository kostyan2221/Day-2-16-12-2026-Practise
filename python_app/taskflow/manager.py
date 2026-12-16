"""TaskManager с внедрением зависимостей и EventBus (Python)."""

from typing import Dict, List, Optional

from .contracts import IStorage
from .events import EventBus
from .exceptions import TaskNotFoundError
from .history import History
from .models import Priority, Status, Task
from .validator import validate_task_data


class TaskManager:
    def __init__(self, storage: IStorage, bus: EventBus,
                 history: Optional[History] = None) -> None:
        self._storage = storage
        self._bus = bus
        self._history = history or History()
        self._tasks: Dict[int, Task] = {t.id: t for t in storage.load_all()}
        self._next_id = max(self._tasks.keys(), default=0) + 1

    # --- внутренние помощники ---
    def _snapshot(self, action: str) -> None:
        self._history.push(action, self.get_all_tasks(), self._next_id)

    def _emit(self, event: str, payload: object) -> None:
        self._bus.emit(event, payload)

    # --- публичные операции ---
    def add_task(self, title: str, priority: int,
                 tags: Optional[List[str]] = None) -> Task:
        tags = tags or []
        validate_task_data(title, priority, tags)
        self._snapshot("add")
        task = Task(id=self._next_id, title=title.strip(),
                    priority=Priority(priority), tags=list(tags))
        self._tasks[task.id] = task
        self._next_id += 1
        self._emit("task_added", task)
        return task

    def complete_task(self, task_id: int) -> None:
        task = self._tasks.get(task_id)
        if task is None:
            raise TaskNotFoundError(f"Задача с id={task_id} не найдена")
        self._snapshot("complete")
        task.is_done = True
        task.status = Status.DONE
        self._emit("task_completed", task)

    def delete_task(self, task_id: int) -> None:
        if task_id not in self._tasks:
            raise TaskNotFoundError(f"Задача с id={task_id} не найдена")
        self._snapshot("delete")
        removed = self._tasks.pop(task_id)
        self._emit("task_deleted", removed)

    def undo(self) -> bool:
        snap = self._history.pop()
        if snap is None:
            return False
        self._tasks = {t.id: t for t in snap.tasks}
        self._next_id = snap.next_id
        self._emit("task_restored", f"undo:{snap.action}")
        return True

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks.values())

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks.values() if int(t.priority) == priority]

    def get_by_id(self, task_id: int) -> Optional[Task]:
        return self._tasks.get(task_id)

    def search_by_title(self, query: str) -> List[Task]:
        q = query.lower()
        return [t for t in self._tasks.values() if q in t.title.lower()]

    def filter_by_tag(self, tag: str) -> List[Task]:
        return [t for t in self._tasks.values() if tag in t.tags]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks.values() if t.is_done)
        return {"total": total, "done": done, "remaining": total - done}
