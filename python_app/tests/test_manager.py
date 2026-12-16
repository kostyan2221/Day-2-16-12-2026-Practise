"""Unit-тесты TaskManager (Python, FakeStorage)."""

import pytest

from taskflow.events import EventBus
from taskflow.exceptions import StorageError, TaskNotFoundError, ValidationError
from taskflow.manager import TaskManager
from tests.fakes import FakeStorage


def make_mgr(storage=None, bus=None):
    return TaskManager(storage=storage or FakeStorage(), bus=bus or EventBus())


def test_add_task_increments_id():
    mgr = make_mgr()
    t1 = mgr.add_task("Первая задача", 2)
    t2 = mgr.add_task("Вторая задача", 3)
    assert (t1.id, t2.id) == (1, 2)


def test_add_emits_event():
    bus = EventBus()
    events = []
    bus.subscribe("task_added", lambda p: events.append(p))
    mgr = make_mgr(bus=bus)
    t = mgr.add_task("Задача", 1)
    assert events and events[0].id == t.id


def test_add_invalid_title_raises():
    mgr = make_mgr()
    with pytest.raises(ValidationError):
        mgr.add_task("ab", 2)


def test_complete_marks_done():
    mgr = make_mgr()
    t = mgr.add_task("Сделать", 3)
    mgr.complete_task(t.id)
    assert mgr.get_by_id(t.id).is_done is True


def test_complete_unknown_id_raises():
    mgr = make_mgr()
    with pytest.raises(TaskNotFoundError):
        mgr.complete_task(999)


def test_delete_removes_task():
    mgr = make_mgr()
    t = mgr.add_task("Удалить меня", 2)
    mgr.delete_task(t.id)
    assert mgr.get_by_id(t.id) is None


def test_delete_unknown_id_raises():
    mgr = make_mgr()
    with pytest.raises(TaskNotFoundError):
        mgr.delete_task(999)


def test_search_case_insensitive():
    mgr = make_mgr()
    mgr.add_task("Купить Хлеб", 2)
    assert len(mgr.search_by_title("хле")) == 1


def test_filter_by_priority():
    mgr = make_mgr()
    mgr.add_task("Низкий", 1)
    mgr.add_task("Критичный", 4)
    assert len(mgr.get_by_priority(4)) == 1


def test_filter_by_tag():
    mgr = make_mgr()
    mgr.add_task("Задача 1", 2, ["учёба"])
    mgr.add_task("Задача 2", 2, ["быт"])
    assert len(mgr.filter_by_tag("учёба")) == 1


def test_stats():
    mgr = make_mgr()
    a = mgr.add_task("Раз", 2)
    mgr.add_task("Два", 2)
    mgr.complete_task(a.id)
    s = mgr.get_stats()
    assert s == {"total": 2, "done": 1, "remaining": 1}


def test_storage_failure_propagates():
    storage = FakeStorage(fail_on_save=True)
    bus = EventBus()
    mgr = TaskManager(storage=storage, bus=bus)
    # как в Composition Root: автосохранение через подписку на событие
    bus.subscribe("task_added", lambda _p: storage.save_all(mgr.get_all_tasks()))
    with pytest.raises(StorageError):
        mgr.add_task("Задача", 2)


def test_undo_restores_after_delete():
    mgr = make_mgr()
    t = mgr.add_task("Вернуть меня", 2)
    mgr.delete_task(t.id)
    assert mgr.get_by_id(t.id) is None
    assert mgr.undo() is True
    assert mgr.get_by_id(t.id) is not None