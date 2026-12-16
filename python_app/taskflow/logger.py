"""Файловый логгер с метками времени и ротацией по размеру (Python)."""

from datetime import datetime
from pathlib import Path

MAX_LOG_BYTES = 50 * 1024  # 50 КБ (домашнее задание)


class Logger:
    """Пишет события в logs/taskflow.log с датой, уровнем и сообщением."""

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
