"""JSON-хранилище задач TaskFlow (Python)."""

import json
import shutil
from pathlib import Path
from typing import List, Optional

from .exceptions import StorageError
from .models import Priority, Status, Task


class JsonStorage:
    """Хранилище в JSON-файле с бэкапом и защитой от битых файлов."""

    def __init__(self, filepath: str = "data/tasks.json") -> None:
        self._path = Path(filepath)
        self._path.parent.mkdir(parents=True, exist_ok=True)

    def _backup_if_exists(self) -> None:
        if self._path.exists():
            backup = self._path.with_suffix(".bak")
            shutil.copy2(self._path, backup)

    @staticmethod
    def _to_dict(t: Task) -> dict:
        return {
            "id": t.id,
            "title": t.title,
            "priority": int(t.priority),
            "is_done": t.is_done,
            "status": int(t.status),
            "tags": list(t.tags),
        }

    @staticmethod
    def _from_dict(d: dict) -> Task:
        return Task(
            id=int(d["id"]),
            title=str(d["title"]),
            priority=Priority(int(d["priority"])),
            is_done=bool(d.get("is_done", False)),
            status=Status(int(d.get("status", 0))),
            tags=list(d.get("tags", [])),
        )

    def save_all(self, tasks: List[Task]) -> bool:
        try:
            self._backup_if_exists()
            data = [self._to_dict(t) for t in tasks]
            self._path.write_text(
                json.dumps(data, ensure_ascii=False, indent=2),
                encoding="utf-8",
            )
            return True
        except OSError as err:
            raise StorageError(f"Ошибка записи файла: {err}") from err

    def load_all(self) -> List[Task]:
        if not self._path.exists():
            return []
        try:
            raw = json.loads(self._path.read_text(encoding="utf-8"))
            if not isinstance(raw, list):
                raise ValueError("Корень JSON должен быть списком")
            return [self._from_dict(r) for r in raw]
        except (OSError, ValueError, KeyError, TypeError) as err:
            raise StorageError(f"Повреждённый файл данных: {err}") from err

    def find_by_id(self, task_id: int) -> Optional[Task]:
        for t in self.load_all():
            if t.id == task_id:
                return t
        return None
