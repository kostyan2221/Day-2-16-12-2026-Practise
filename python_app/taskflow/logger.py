"""Логгер-подписчик на EventBus (Python)."""

from datetime import datetime
from pathlib import Path

from .events import EventBus

MAX_LOG_BYTES = 50 * 1024


class Logger:
    def __init__(self, log_path: str = "logs/taskflow.log") -> None:
        self._path = Path(log_path)
        self._path.parent.mkdir(parents=True, exist_ok=True)
        self._path.touch(exist_ok=True)

    def _rotate_if_needed(self) -> None:
        if self._path.exists() and self._path.stat().st_size > MAX_LOG_BYTES:
            backup = self._path.with_suffix(".log.1")
            if backup.exists():
                backup.unlink()
            self._path.rename(backup)
            self._path.touch(exist_ok=True)

    def _write(self, level: str, message: str) -> None:
        self._rotate_if_needed()
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        with self._path.open("a", encoding="utf-8") as f:
            f.write(f"{ts} | {level:<7} | {message}\n")

    def info(self, message: str) -> None:
        self._write("INFO", message)

    def warning(self, message: str) -> None:
        self._write("WARNING", message)

    def error(self, message: str) -> None:
        self._write("ERROR", message)

    def subscribe(self, bus: EventBus) -> None:
        bus.subscribe("task_added", lambda p: self.info(f"task_added: {p}"))
        bus.subscribe("task_completed", lambda p: self.info(f"task_completed: {p}"))
        bus.subscribe("task_deleted", lambda p: self.info(f"task_deleted: {p}"))
