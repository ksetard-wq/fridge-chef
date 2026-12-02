# HTTP API

Все ответы - JSON в UTF-8.

## GET /api/recipes
Список всех рецептов.

## GET /api/recipes/{id}
Один рецепт. `404`, если не найден.

## GET /api/categories
Объект `{ "soup": "Суп", "salad": "Салат", ... }` для фильтра.

## POST /api/search
Подбор рецептов по продуктам.

Запрос:
```json
{
  "ingredients": ["яйца", "молоко", "соль"],
  "strategy": "partial",
  "maxMissing": 2,
  "category": "breakfast",
  "maxMinutes": 30
}
```
| Поле | Тип | По умолчанию | Описание |
|---|---|---|---|
| `ingredients` | массив строк | обязательное | продукты в холодильнике |
| `strategy` | `exact` / `partial` / `scored` | `partial` | алгоритм подбора |
| `maxMissing` | число | 2 | сколько продуктов можно докупить (для `partial`) |
| `category` | строка | пусто (любая) | `soup`, `salad`, `main`, `breakfast`, `dessert` |
| `maxMinutes` | число | 0 (без ограничения) | максимальное время приготовления |

Ответ:
```json
{
  "strategy": "partial",
  "count": 1,
  "results": [
    {
      "id": 4, "title": "Омлет", "category": "breakfast", "categoryTitle": "Завтрак",
      "minutes": 10, "ingredients": ["яйца", "молоко", "соль", "масло"],
      "steps": ["..."],
      "score": 0.75, "have": ["яйца", "молоко", "соль"], "missing": ["масло"]
    }
  ]
}
```
Ошибки: `400` с телом `{"error": "..."}`.

## Избранное

| Метод и путь | Описание |
|---|---|
| `GET /api/favorites` | `{"ids": [1, 4, 7]}` - id избранных рецептов |
| `POST /api/favorites/{id}` | добавить рецепт в избранное; `404`, если рецепта нет |
| `DELETE /api/favorites/{id}` | убрать из избранного |

Каждый из методов возвращает актуальный `{"ids": [...]}`.

## Список покупок

Во всех ответах: `{"count": 2, "items": [{"name": "молоко", "bought": false}, ...]}`.

| Метод и путь | Тело запроса | Описание |
|---|---|---|
| `GET /api/shopping` | - | текущий список |
| `POST /api/shopping` | `{"items": ["молоко", "яйца"]}` | добавить; дубликаты («помидор»/«помидоры») пропускаются |
| `POST /api/shopping/toggle` | `{"name": "молоко"}` | отметить/снять отметку «куплено»; `404`, если пункта нет |
| `POST /api/shopping/remove` | `{"name": "молоко"}` | удалить пункт |
| `POST /api/shopping/clear` | `{"onlyBought": true}` | убрать купленное; без параметра очищает всё |

Данные хранятся в `data/userdata.json` (файл создаётся сам, в Git не попадает).
