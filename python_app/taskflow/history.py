"""История действий для команды undo (Memento, Python)."""

from dataclasses import dataclass
from typing import List, Optional

from .models import Task


@dataclass
class Snapshot:
    action: str
    tasks: List[Task]
    next_id: int


class History:
    def __init__(self) -> None:
        self._stack: List[Snapshot] = []

    def push(self, action: str, tasks: List[Task], next_id: int) -> None:
        # Копируем задачи, чтобы изменения после снимка не портили историю
        copies = [
            Task(id=t.id, title=t.title, priority=t.priority,
                 is_done=t.is_done, status=t.status, tags=list(t.tags))
            for t in tasks
        ]
        self._stack.append(Snapshot(action=action, tasks=copies, next_id=next_id))

    def pop(self) -> Optional[Snapshot]:
        return self._stack.pop() if self._stack else None

    def can_undo(self) -> bool:
        return bool(self._stack)
