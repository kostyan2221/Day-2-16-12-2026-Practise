"""Модуль валидации TaskFlow (Python). Кидает ValidationError."""

from typing import List

from .exceptions import ValidationError


def validate_title(title: str) -> None:
    clean = title.strip()
    if clean == "":
        raise ValidationError("Название задачи не может быть пустым")
    if len(clean) < 3:
        raise ValidationError("Название задачи должно содержать минимум 3 символа")


def validate_priority(priority: int) -> None:
    if priority not in (1, 2, 3, 4):
        raise ValidationError("Приоритет должен быть числом от 1 до 4")


def validate_tags(tags: List[str]) -> None:
    for tag in tags:
        if not isinstance(tag, str) or tag.strip() == "":
            raise ValidationError("Тег не может быть пустым")
        if len(tag) > 20:
            raise ValidationError("Тег не может быть длиннее 20 символов")
    if len(tags) != len(set(tags)):
        raise ValidationError("Теги не должны повторяться")


def validate_task_data(title: str, priority: int,
                       tags: List[str] | None = None) -> None:
    validate_title(title)
    validate_priority(priority)
    if tags is not None:
        validate_tags(tags)
