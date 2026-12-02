# Архитектура

```
Браузер (web/)  ──HTTP/JSON──►  server/ (RecipeServer)
                                   │
                                   ▼
                      matching/  (Matcher + MatchStrategy)
                                   │
                    ┌──────────────┴──────────────┐
                    ▼                             ▼
             domain/ (Recipe, Fridge, Text)   storage/ (Repository<T>, JsonLoader)
                                                     │
                                              data/recipes.json
```

## Слои
- **domain** - предметная область. `Recipe` - абстрактный базовый класс с виртуальными `category()` и `categoryTitle()`; наследники `Soup`, `Salad`, `MainDish`, `Breakfast`, `Dessert`. `Fridge` хранит нормализованные названия продуктов в `unordered_set`. `text::normalize` приводит названия к единому виду.
- **matching** - подбор. `MatchStrategy` - интерфейс (`score(MatchInfo)`), три реализации. `search()` прогоняет все рецепты через выбранную стратегию и сортирует результат. `makeStrategy()` - фабрика по имени.
- **storage** - `Repository<T>` (шаблон, владеет объектами через `unique_ptr`) и `JsonLoader`, который создаёт нужный подкласс `Recipe` по полю `category`.
- **server** - REST API и раздача статики на cpp-httplib. Эндпоинты избранного и списка покупок вынесены в `UserRoutes`.

## Избранное и список покупок
- `Favorites` (домен) - `std::set<int>` с id рецептов.
- `ShoppingList` (домен) - пункты с отметкой «куплено»; дубликаты определяются через `text::normalize`, поэтому «помидор» и «Помидоры» - один пункт.
- `UserData` + `loadUserData`/`saveUserData` (storage) - JSON-файл `data/userdata.json`, запись через временный файл.
- `UserState` (server) - данные + `std::mutex`, так как сервер обрабатывает запросы в нескольких потоках.

## Паттерны
- **Strategy** - взаимозаменяемые алгоритмы подбора (`MatchStrategy`).
- **Factory** - `makeStrategy`, `makeRecipe` в `JsonLoader`.
- **Repository** - `Repository<T>` скрывает способ хранения.

## Почему так
Логика (`fridge_core`) собрана в отдельную библиотеку без сетевого кода, поэтому её удобно тестировать unit-тестами. Сервер - тонкая обёртка над ней.
