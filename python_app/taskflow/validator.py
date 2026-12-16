"""Модуль валидации входных данных TaskFlow (Python)."""

from typing import List, Tuple


def validate_title(title: str) -> Tuple[bool, str]:
    """Проверяет заголовок задачи."""
    if title.strip() == "":
        return False, "Название задачи не может быть пустым"
    if len(title.strip()) < 3:
        return False, "Название задачи должно содержать минимум 3 символа"
    return True, "OK"


def validate_priority(priority: int) -> Tuple[bool, str]:
    """Проверяет приоритет (1..4)."""
    if priority not in (1, 2, 3, 4):
        return False, "Приоритет должен быть числом от 1 до 4"
    return True, "OK"


def validate_tags(tags: List[str]) -> Tuple[bool, str]:
    """Проверяет теги: не пустые, без дубликатов, не длиннее 20 символов."""
    for tag in tags:
        if not isinstance(tag, str) or tag.strip() == "":
            return False, "Тег не может быть пустым"
        if len(tag) > 20:
            return False, "Тег не может быть длиннее 20 символов"
    if len(tags) != len(set(tags)):
        return False, "Теги не должны повторяться"
    return True, "OK"


def validate_task_data(title: str, priority: int,
                       tags: List[str] | None = None) -> Tuple[bool, str]:
    """Общая проверка данных задачи."""
    ok, msg = validate_title(title)
    if not ok:
        return False, msg
    ok, msg = validate_priority(priority)
    if not ok:
        return False, msg
    if tags is not None:
        ok, msg = validate_tags(tags)
        if not ok:
            return False, msg
    return True, "OK"