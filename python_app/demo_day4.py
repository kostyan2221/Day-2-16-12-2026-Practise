"""Проверка обработки ошибок и логирования (Python)."""

from taskflow.exceptions import TaskFlowError
from taskflow.manager import TaskManager


def main() -> None:
    mgr = TaskManager()

    # 1. Валидное добавление
    t = mgr.add_task("Сделать отчёт", 3, ["работа"])
    print("Добавлено:", t)

    # 2. Аварийные ситуации — ловим на границе
    cases = [
        ("пустое имя", lambda: mgr.add_task("", 2)),
        ("короткое имя", lambda: mgr.add_task("ab", 2)),
        ("приоритет -5", lambda: mgr.add_task("Тест", -5)),
        ("приоритет 99", lambda: mgr.add_task("Тест", 99)),
        ("несуществующий ID (complete)", lambda: mgr.complete_task(999)),
        ("несуществующий ID (delete)", lambda: mgr.delete_task(999)),
    ]

    for name, action in cases:
        try:
            action()
            print(f"[FAIL] {name}: исключения не было!")
        except TaskFlowError as e:
            print(f"[OK] {name}: перехвачено {type(e).__name__}: {e}")
        except Exception as e:
            print(f"[FAIL] {name}: неожиданное {type(e).__name__}: {e}")

    print("Всего задач:", len(mgr.get_all_tasks()))
    print("Лог записан в logs/taskflow.log")


if __name__ == "__main__":
    main()
