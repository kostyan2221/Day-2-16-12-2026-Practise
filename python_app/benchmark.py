"""Бенчмарк TaskManager (Python): реальная запись на диск vs batch."""

import time
import tracemalloc

from taskflow.events import EventBus
from taskflow.history import History
from taskflow.manager import TaskManager


class SlowDiskStorage:
    """Имитация медленного диска: пишет файл на каждое сохранение."""

    def __init__(self, path="tmp_bench.json"):
        self._path = path
        self._cache = ""

    def save_all(self, tasks):
        # имитация реальной сериализации и записи
        self._cache = "|".join(f"{t.id}:{t.title}" for t in tasks)
        with open(self._path, "w", encoding="utf-8") as f:
            f.write(self._cache)
        return True

    def load_all(self):
        return []
    def find_by_id(self, task_id):
        return None


def run(optimized: bool, n: int = 2000):
    storage = SlowDiskStorage()
    bus = EventBus()
    mgr = TaskManager(
        storage=storage, bus=bus, history=History(),
        auto_save=not optimized,
        track_history=False,
    )

    tracemalloc.start()
    t0 = time.perf_counter()

    for i in range(1, n + 1):
        mgr.add_task(f"Task #{i}", (i % 4) + 1, ["bulk"])

    for i in range(1, n // 2 + 1):
        mgr.get_by_id(i)

    for i in range(1, n // 2 + 1, 2):
        mgr.complete_task(i)

    if optimized:
        mgr.flush()

    dt = time.perf_counter() - t0
    _, peak = tracemalloc.get_traced_memory()
    tracemalloc.stop()
    return dt, peak


if __name__ == "__main__":
    print("=== DO optimizacii (save_all на каждое изменение) ===")
    dt_before, peak_before = run(optimized=False)
    print(f"  Vremya: {dt_before:.4f} c | Pik RAM: {peak_before / 1024:.1f} KB")

    print("=== POSLE optimizacii (batch, одна запись в конце) ===")
    dt_after, peak_after = run(optimized=True)
    print(f"  Vremya: {dt_after:.4f} c | Pik RAM: {peak_after / 1024:.1f} KB")

    print(f"Uskorenie: x{dt_before / dt_after:.1f}")
