"""Unit-тесты валидатора (Python)."""

import pytest

from taskflow.exceptions import ValidationError
from taskflow.validator import validate_priority, validate_tags, validate_task_data, validate_title


def test_valid_title():
    validate_title("Купить хлеб")  # не должно бросать


@pytest.mark.parametrize("bad", ["", "   ", "ab", " a "])
def test_invalid_title_raises(bad):
    with pytest.raises(ValidationError):
        validate_title(bad)


@pytest.mark.parametrize("pr", [1, 2, 3, 4])
def test_valid_priority(pr):
    validate_priority(pr)


@pytest.mark.parametrize("pr", [0, 5, -1, 100])
def test_invalid_priority_raises(pr):
    with pytest.raises(ValidationError):
        validate_priority(pr)


def test_tags_ok():
    validate_tags(["быт", "учёба"])


@pytest.mark.parametrize("tags", [[""], ["   "], ["a" * 21], ["x", "x"]])
def test_invalid_tags_raises(tags):
    with pytest.raises(ValidationError):
        validate_tags(tags)


def test_full_validate_ok():
    validate_task_data("Нормальная задача", 2, ["a", "b"])


def test_full_validate_bad_priority():
    with pytest.raises(ValidationError):
        validate_task_data("Нормальная задача", 9)
