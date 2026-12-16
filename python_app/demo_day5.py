"""Проверка сохранения/загрузки и битых файлов (Python)."""

from pathlib import Path

from taskflow.exceptions import StorageError
from taskflow.manager import TaskManager
from taskflow.storage import JsonStorage


def main() -> None:
    path = "data/demo_tasks.json"
    p = Path(path)
    if p.exists():
        p.unlink()

    print("=== Создаём 3 задачи и сохраняем ===")
    storage = JsonStorage(path)
    mgr = TaskManager(storage=storage)
    mgr.add_task("Купить хлеб", 2, ["быт"])
    mgr.add_task("Сделать лабу", 4, ["учёба", "срочно"])
    mgr.add_task("Позвонить маме", 3, ["семья"])
    print("Сохранено задач:", len(mgr.get_all_tasks()))

    print("\n=== Имитируем перезапуск (новый менеджер с тем же файлом) ===")
    storage2 = JsonStorage(path)
    mgr2 = TaskManager(storage=storage2)
    for t in mgr2.get_all_tasks():
        print(" ", t)

    print("\n=== Добавляем 4-ю задачу (проверяем next_id) ===")
    new_task = mgr2.add_task("Новая задача", 1)
    print("Новый id:", new_task.id, "(ожидается 4)")

    print("\n=== Ломаем файл и проверяем StorageError ===")
    p.write_text("{ это не json", encoding="utf-8")
    try:
        storage2.load_all()
        print("[FAIL] StorageError не выброшен")
    except StorageError as e:
        print("[OK] StorageError:", e)

    print("\n=== Проверяем бэкап ===")
    backup = p.with_suffix(".bak")
    print("Бэкап существует:", backup.exists(), "->", backup)

    if p.exists():
        p.unlink()
    if backup.exists():
        backup.unlink()


if __name__ == "__main__":
    main()
