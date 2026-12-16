"""Интерактивный CLI-контроллер TaskFlow (Python)."""

from typing import List

from .exceptions import TaskFlowError
from .manager import TaskManager
from .models import Priority, Task


class CLIController:
    COMMANDS = ("add", "list", "done", "del", "stats", "filter", "undo", "exit")

    def __init__(self, manager: TaskManager) -> None:
        self._manager = manager

    # --- форматирование ---
    @staticmethod
    def _format_task(t: Task) -> str:
        mark = "x" if t.is_done else " "
        tags = ",".join(t.tags) if t.tags else "-"
        return (f"[{mark}] #{t.id:<3} {t.title:<30} "
                f"priority={int(t.priority)} tags={tags}")

    def _format_table(self, tasks: List[Task]) -> str:
        if not tasks:
            return "  (нет задач)"
        return "\n".join("  " + self._format_task(t) for t in tasks)

    # --- команды ---
    def _cmd_add(self, args: List[str]) -> None:
        if len(args) < 2:
            print("Использование: add <title> <priority 1..4> [tag1,tag2]")
            return
        title = args[0]
        try:
            priority = int(args[1])
        except ValueError:
            print("Ошибка: приоритет должен быть числом")
            return
        tags = [x.strip() for x in args[2].split(",")] if len(args) >= 3 else []
        tags = [x for x in tags if x]
        t = self._manager.add_task(title, priority, tags)
        print(f"Добавлено: {self._format_task(t)}")

    def _cmd_list(self, args: List[str]) -> None:
        print(self._format_table(self._manager.get_all_tasks()))

    def _cmd_done(self, args: List[str]) -> None:
        if not args:
            print("Использование: done <id>")
            return
        try:
            task_id = int(args[0])
        except ValueError:
            print("Ошибка: id должен быть числом")
            return
        self._manager.complete_task(task_id)
        print(f"Задача #{task_id} выполнена")

    def _cmd_del(self, args: List[str]) -> None:
        if not args:
            print("Использование: del <id>")
            return
        try:
            task_id = int(args[0])
        except ValueError:
            print("Ошибка: id должен быть числом")
            return
        self._manager.delete_task(task_id)
        print(f"Задача #{task_id} удалена")

    def _cmd_stats(self, args: List[str]) -> None:
        s = self._manager.get_stats()
        print(f"Всего: {s['total']} | Выполнено: {s['done']} | Осталось: {s['remaining']}")

    def _cmd_filter(self, args: List[str]) -> None:
        if not args:
            print("Использование: filter priority <1..4> | filter tag <tag>")
            return
        mode = args[0]
        if mode == "priority" and len(args) >= 2:
            try:
                pr = int(args[1])
            except ValueError:
                print("Ошибка: приоритет должен быть числом")
                return
            print(self._format_table(self._manager.get_by_priority(pr)))
        elif mode == "tag" and len(args) >= 2:
            print(self._format_table(self._manager.filter_by_tag(args[1])))
        else:
            print("Неизвестный фильтр. Доступно: priority <n>, tag <name>")

    def _cmd_undo(self, args: List[str]) -> None:
        if self._manager.undo():
            print("Последнее действие отменено")
        else:
            print("Нечего отменять")

    def run(self) -> None:
        print("TaskFlow CLI. Введите 'help' для списка команд.")
        while True:
            try:
                line = input("> ").strip()
            except EOFError:
                break
            if not line:
                continue
            parts = line.split()
            cmd = parts[0].lower()
            args = parts[1:]

            if cmd in ("exit", "quit"):
                print("Пока!")
                break
            if cmd == "help":
                print("Команды: " + ", ".join(self.COMMANDS))
                continue

            handler = {
                "add": self._cmd_add,
                "list": self._cmd_list,
                "done": self._cmd_done,
                "del": self._cmd_del,
                "stats": self._cmd_stats,
                "filter": self._cmd_filter,
                "undo": self._cmd_undo,
            }.get(cmd)

            if handler is None:
                print(f"Неизвестная команда: {cmd}")
                continue

            try:
                handler(args)
            except TaskFlowError as e:
                print(f"Ошибка ({type(e).__name__}): {e}")
            except Exception as e:
                print(f"Неожиданная ошибка: {e}")
