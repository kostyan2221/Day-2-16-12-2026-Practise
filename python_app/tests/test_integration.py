"""Интеграционный тест с реальным файлом (Python)."""

from taskflow.events import EventBus
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def test_save_and_reload_via_real_file(tmp_path):
    path = tmp_path / "tasks.json"
    storage = JsonStorage(str(path))
    bus = EventBus()
    mgr = TaskManager(storage=storage, bus=bus)

    # автосохранение через подписку, как в main.py
    for ev in ("task_added", "task_completed", "task_deleted", "task_restored"):
        bus.subscribe(ev, lambda _p: storage.save_all(mgr.get_all_tasks()))

    a = mgr.add_task("Купить хлеб", 2, ["быт"])
    mgr.add_task("Сделать лабу", 4, ["учёба"])
    mgr.complete_task(a.id)

    # перезапуск: новый менеджер с тем же файлом
    storage2 = JsonStorage(str(path))
    mgr2 = TaskManager(storage=storage2, bus=EventBus())
    tasks = mgr2.get_all_tasks()
    assert len(tasks) == 2
    assert tasks[0].title == "Купить хлеб"
    assert tasks[0].is_done is True
    assert tasks[1].tags == ["учёба"]
