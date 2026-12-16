"""Демонстрация работы TaskManager и Validator (Python)."""

from taskflow.manager import TaskManager


def main() -> None:
    manager = TaskManager()

    print("=== Добавление задач ===")
    res = [
        manager.add_task("Купить хлеб", 2, ["быт"]),
        manager.add_task("Сделать лабу", 4, ["учёба", "срочно"]),
        manager.add_task("ab", 2),               # ошибка: короткий заголовок
        manager.add_task("Позвонить", 99),        # ошибка: приоритет вне диапазона
        manager.add_task("Погулять", 1, ["", "спорт"]),  # ошибка: пустой тег
    ]
    for ok, msg, task in res:
        print(f"  ok={ok} | {msg} | task={task}")

    print("\n=== Все задачи ===")
    for t in manager.get_all_tasks():
        print(" ", t)

    print("\n=== Завершаем задачу id=1 ===")
    print(" ", manager.complete_task(1))

    print("\n=== Удаляем задачу id=2 ===")
    print(" ", manager.delete_task(2))

    print("\n=== Фильтр по приоритету 4 ===")
    print(" ", manager.get_by_priority(4))

    print("\n=== Поиск по 'хле' ===")
    print(" ", manager.search_by_title("хле"))

    print("\n=== Статистика ===")
    print(" ", manager.get_stats())


if __name__ == "__main__":
    main()