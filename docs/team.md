# Команда и роли

| Участник | GitHub | Роль | Зона ответственности |
|---|---|---|---|
| ФИО 1 | @user1 | Core-разработчик | Нормализация текста, модели `Recipe`/`Fridge`, стратегии подбора, `Matcher` |
| ФИО 2 | @user2 | Backend-разработчик | CMake, `Repository<T>`, `JsonLoader`, база рецептов, HTTP API |
| ФИО 3 | @user3 | Frontend / QA / документация | Веб-интерфейс, тесты данных, доска задач, отчёт, презентация |

## Правила работы
- Ветки: `main` (стабильная), `develop` (интеграция), `feature/<задача>`.
- В `main` и `develop` напрямую не пушим: только Pull Request с ревью от другого участника.
- Сообщения коммитов: `feat:`, `fix:`, `test:`, `docs:`, `refactor:`, `chore:`.
- В каждом PR - ссылка на Issue (`Closes #N`).
- Задачи ведём на доске GitHub Projects (Backlog → In progress → Review → Done).
