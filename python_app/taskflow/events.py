"""Шина событий (EventBus) TaskFlow (Python)."""

from typing import Callable, Dict, List

EventCallback = Callable[[object], None]


class EventBus:
    def __init__(self) -> None:
        self._subs: Dict[str, List[EventCallback]] = {}

    def subscribe(self, event: str, fn: EventCallback) -> None:
        self._subs.setdefault(event, []).append(fn)

    def emit(self, event: str, payload: object) -> None:
        for fn in self._subs.get(event, []):
            fn(payload)
