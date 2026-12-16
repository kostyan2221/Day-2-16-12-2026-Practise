"""TaskManager (Python): DI, EventBus, O(1) индекс, batch-режим."""

from typing import Dict, List, Optional, Set

from .contracts import IStorage
from .events import EventBus
from .exceptions import TaskNotFoundError
from .history import History
from .models import Priority, Status, Task
from .validator import validate_task_data


class TaskManager:
    def __init__(self, storage: IStorage, bus: EventBus,
                 history: Optional[History] = None,
                 auto_save: bool = True,
                 track_history: bool = True) -> None:
        self._storage = storage
        self._bus = bus
        self._history = history or History()
        self._auto_save = auto_save
        self._track_history = track_history
        self._tasks: Dict[int, Task] = {t.id: t for t in storage.load_all()}
        self._next_id = max(self._tasks.keys(), default=0) + 1
        self._tag_index: Dict[str, Set[int]] = {}
        self._rebuild_tag_index()

    def _rebuild_tag_index(self) -> None:
        self._tag_index.clear()
        for tid, t in self._tasks.items():
            for tag in t.tags:
                self._tag_index.setdefault(tag, set()).add(tid)

    def flush(self) -> None:
        """Явная запись на диск (для batch-режима)."""
        if self._storage is not None:
            self._storage.save_all(list(self._tasks.values()))

    def _after_change(self) -> None:
        if self._auto_save:
            self.flush()

    def add_task(self, title: str, priority: int,
                 tags: Optional[List[str]] = None) -> Task:
        tags = tags or []
        validate_task_data(title, priority, tags)
        if self._track_history:
            self._history.push("add", self.get_all_tasks(), self._next_id)
        t = Task(id=self._next_id, title=title.strip(),
                 priority=Priority(priority), tags=list(tags))
        self._tasks[t.id] = t
        self._next_id += 1
        for tag in t.tags:
            self._tag_index.setdefault(tag, set()).add(t.id)
        self._bus.emit("task_added", t)
        self._after_change()
        return t

    def complete_task(self, task_id: int) -> None:
        t = self._tasks.get(task_id)
        if t is None:
            raise TaskNotFoundError(f"id={task_id}")
        if self._track_history:
            self._history.push("complete", self.get_all_tasks(), self._next_id)
        t.is_done = True
        t.status = Status.DONE
        self._bus.emit("task_completed", t)
        self._after_change()

    def delete_task(self, task_id: int) -> None:
        if task_id not in self._tasks:
            raise TaskNotFoundError(f"id={task_id}")
        if self._track_history:
            self._history.push("delete", self.get_all_tasks(), self._next_id)
        t = self._tasks.pop(task_id)
        for tag in t.tags:
            if tag in self._tag_index:
                self._tag_index[tag].discard(task_id)
        self._bus.emit("task_deleted", t)
        self._after_change()

    def undo(self) -> bool:
        snap = self._history.pop()
        if snap is None:
            return False
        self._tasks = {t.id: t for t in snap.tasks}
        self._next_id = snap.next_id
        self._rebuild_tag_index()
        self._bus.emit("task_restored", f"undo:{snap.action}")
        self._after_change()
        return True

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks.values())

    def get_by_id(self, task_id: int) -> Optional[Task]:
        return self._tasks.get(task_id)

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks.values() if int(t.priority) == priority]

    def filter_by_tag(self, tag: str) -> List[Task]:
        ids = self._tag_index.get(tag, set())
        return [self._tasks[i] for i in ids if i in self._tasks]

    def search_by_title(self, query: str) -> List[Task]:
        q = query.lower()
        return [t for t in self._tasks.values() if q in t.title.lower()]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks.values() if t.is_done)
        return {"total": total, "done": done, "remaining": total - done}
