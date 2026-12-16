"""Composition Root TaskFlow (Python)."""

from taskflow.cli import CLIController
from taskflow.events import EventBus
from taskflow.logger import Logger
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def main() -> None:
    storage = JsonStorage("data/tasks.json")
    bus = EventBus()
    logger = Logger("logs/taskflow.log")
    logger.subscribe(bus)

    manager = TaskManager(storage=storage, bus=bus)

    # автосохранение через события — менеджер сам ничего не вызывает
    def persist(_payload: object) -> None:
        storage.save_all(manager.get_all_tasks())

    for event in ("task_added", "task_completed", "task_deleted", "task_restored"):
        bus.subscribe(event, persist)

    cli = CLIController(manager)
    cli.run()


if __name__ == "__main__":
    main()
