# TaskFlow — Спецификация контрактов (День 2)

## Модель данных `Task`
| Поле      | Тип (Py / C++)                  | По умолчанию       | Описание                    |
|-----------|----------------------------------|--------------------|-----------------------------|
| id        | int                              | —                  | Уникальный идентификатор    |
| title     | str / std::string                | —                  | Заголовок задачи            |
| priority  | Priority (IntEnum / enum class)  | MEDIUM (2)         | 1..4: LOW..CRITICAL         |
| is_done   | bool                             | false              | Флаг выполнения             |
| status    | Status (IntEnum / enum class)    | TODO (0)           | TODO / IN_PROGRESS / DONE   |
| tags      | list[str] / vector<string>       | []                 | Список тегов                |

## Контракт `IStorage`
- `save_all(tasks: list[Task]) -> bool`
- `load_all() -> list[Task]`
- `find_by_id(task_id: int) -> Task | None`

## Контракт `ITaskManager` (CRUD + фильтрация)
- `create_task(title, priority, tags) -> Task`
- `get_task(task_id) -> Task | None`
- `list_tasks() -> list[Task]`
- `update_task(task_id, title?, priority?, is_done?, tags?) -> Task | None`
- `delete_task(task_id) -> bool`
- `filter_by_priority(priority) -> list[Task]`
- `filter_by_status(is_done) -> list[Task]`
- `filter_by_tag(tag: str) -> list[Task]`

## Заглушки (stubs)
`InMemoryStorageStub` и `TaskManagerStub` реализуют интерфейсы,
бизнес-логика помечена `TODO` и будет реализована на Дне 3.