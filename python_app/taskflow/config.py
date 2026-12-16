"""Модуль конфигурации TaskFlow (Python)."""

APP_NAME = "TaskFlow CLI"
VERSION = "0.1.0"


def get_banner() -> str:
    """Возвращает приветственный баннер приложения."""
    return f"{APP_NAME} v{VERSION} — Модульный трекер задач"