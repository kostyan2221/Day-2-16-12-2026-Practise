"""Сквозной сценарий Дня 6 (Python, без input)."""

from taskflow.events import EventBus
from taskflow.history import History
from taskflow.logger import Logger
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def main() -> None:
    storage = JsonStorage("data/demo6.json")
    bus = EventBus()
    logger = Logger("logs/demo6.log")
    logger.subscribe(bus)
    mgr = TaskManager(storage=storage, bus=bus, history=History())

    def persist(_p: object) -> None:
        storage.save_all(mgr.get_all_tasks())
    for ev in ("task_added", "task_completed", "task_deleted", "task_restored"):
        bus.subscribe(ev, persist)

    a = mgr.add_task("Купить хлеб", 2, ["быт"])
    b = mgr.add_task("Сделать лабу", 4, ["учёба"])
    mgr.complete_task(a.id)
    mgr.delete_task(b.id)
    print("После операций:", [f"#{t.id} {t.title}" for t in mgr.get_all_tasks()])
    mgr.undo()  # отменяем удаление b
    print("После undo del:", [f"#{t.id} {t.title}" for t in mgr.get_all_tasks()])
    mgr.undo()  # отменяем complete a
    print("После undo complete:", [f"#{t.id} {t.title} done={t.is_done}" for t in mgr.get_all_tasks()])

    print("Лог:", open("logs/demo6.log", encoding="utf-8").read().strip().splitlines()[-3:])
    print("Сохранено в data/demo6.json")


if __name__ == "__main__":
    main()
