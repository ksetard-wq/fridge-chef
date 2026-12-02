// ---------- Состояние ----------
const ingredients = [];          // продукты в холодильнике (ввод пользователя)
const favoriteIds = new Set();   // id избранных рецептов
let allRecipes = [];             // все рецепты (для вкладки "Избранное")
let shopping = [];               // [{name, bought}]

const $ = (id) => document.getElementById(id);

// Безопасное создание элементов (без innerHTML - защита от XSS)
function el(tag, className, text) {
  const e = document.createElement(tag);
  if (className) e.className = className;
  if (text !== undefined) e.textContent = text;
  return e;
}

async function api(method, url, body) {
  const resp = await fetch(url, {
    method,
    headers: body ? { 'Content-Type': 'application/json' } : undefined,
    body: body ? JSON.stringify(body) : undefined,
  });
  const data = await resp.json().catch(() => ({}));
  if (!resp.ok) throw new Error(data.error || 'Ошибка сервера');
  return data;
}

let toastTimer;
function toast(msg) {
  const t = $('toast');
  t.textContent = msg;
  t.classList.remove('hidden');
  clearTimeout(toastTimer);
  toastTimer = setTimeout(() => t.classList.add('hidden'), 2200);
}

// Обёртка: показывает ошибку, а не роняет страницу
const safe = (fn) => async (...args) => {
  try { await fn(...args); } catch (e) { toast('Ошибка: ' + e.message); }
};

// ---------- Вкладки ----------
function showTab(name) {
  ['search', 'favorites', 'shopping'].forEach((t) => $('tab-' + t).classList.toggle('hidden', t !== name));
  document.querySelectorAll('.tab').forEach((b) => b.classList.toggle('active', b.dataset.tab === name));
  if (name === 'favorites') renderFavorites();
}

// ---------- Ввод продуктов ----------
function renderChips() {
  const box = $('chips');
  box.replaceChildren();
  ingredients.forEach((name, i) => {
    const chip = el('span', 'chip', name);
    const x = el('button', null, '×');
    x.type = 'button';
    x.addEventListener('click', () => { ingredients.splice(i, 1); renderChips(); });
    chip.appendChild(x);
    box.appendChild(chip);
  });
}

function splitList(raw) {
  return raw.split(/[,;\n]/).map((s) => s.trim()).filter(Boolean);
}

function addProducts(raw) {
  splitList(raw).forEach((name) => {
    if (!ingredients.some((x) => x.toLowerCase() === name.toLowerCase())) ingredients.push(name);
  });
  renderChips();
}

// ---------- Карточки рецептов ----------
function makeStar(id) {
  const b = el('button', 'star');
  b.type = 'button';
  b.dataset.id = id;
  b.title = 'В избранное';
  b.textContent = favoriteIds.has(id) ? '★' : '☆';
  b.addEventListener('click', (e) => { e.stopPropagation(); safe(toggleFavorite)(id); });
  return b;
}

function refreshStars() {
  document.querySelectorAll('.star').forEach((b) => {
    b.textContent = favoriteIds.has(Number(b.dataset.id)) ? '★' : '☆';
  });
  $('fav-count').textContent = favoriteIds.size ? '(' + favoriteIds.size + ')' : '';
}

function makeCard(r) {
  const card = el('div', 'card');
  const head = el('div', 'card-head');
  head.appendChild(el('h3', null, r.title));
  head.appendChild(makeStar(r.id));
  card.appendChild(head);

  const meta = el('div', 'meta');
  if (r.score !== undefined) meta.appendChild(el('span', 'badge', Math.round(r.score * 100) + '%'));
  meta.appendChild(el('span', null, r.categoryTitle));
  meta.appendChild(el('span', null, '⏱ ' + r.minutes + ' мин'));
  card.appendChild(meta);

  if (r.missing) {
    if (r.missing.length) card.appendChild(el('div', 'missing', 'Не хватает: ' + r.missing.join(', ')));
    else card.appendChild(el('div', 'complete', 'Все продукты есть!'));
  }
  card.addEventListener('click', () => { if (window.openRecipe) window.openRecipe(r); });
  return card;
}

function renderResults(results) {
  const box = $('results');
  box.replaceChildren(...results.map(makeCard));
}

// ---------- Поиск ----------
async function search() {
  if (!ingredients.length) { $('status').textContent = 'Сначала добавьте хотя бы один продукт.'; return; }
  $('status').textContent = 'Ищем...';
  try {
    const data = await api('POST', '/api/search', {
      ingredients,
      strategy: $('strategy').value,
      maxMissing: Number($('max-missing').value) || 0,
      category: $('category').value,
      maxMinutes: Number($('max-minutes').value) || 0,
    });
    renderResults(data.results);
    $('status').textContent = data.count
      ? 'Найдено блюд: ' + data.count
      : 'Ничего не нашлось. Попробуйте добавить продуктов или смените режим.';
  } catch (e) {
    $('status').textContent = 'Ошибка: ' + e.message;
  }
}

async function loadCategories() {
  try {
    const cats = await api('GET', '/api/categories');
    Object.entries(cats).forEach(([key, title]) => {
      const o = el('option', null, title);
      o.value = key;
      $('category').appendChild(o);
    });
  } catch (_) { /* категории - необязательная часть */ }
}

// ---------- Избранное ----------
async function loadFavorites() {
  const data = await api('GET', '/api/favorites');
  favoriteIds.clear();
  data.ids.forEach((id) => favoriteIds.add(id));
  refreshStars();
}

async function toggleFavorite(id) {
  if (favoriteIds.has(id)) {
    await api('DELETE', '/api/favorites/' + id);
    favoriteIds.delete(id);
    toast('Убрано из избранного');
  } else {
    await api('POST', '/api/favorites/' + id);
    favoriteIds.add(id);
    toast('Добавлено в избранное ⭐');
  }
  refreshStars();
  if (!$('tab-favorites').classList.contains('hidden')) renderFavorites();
}

function renderFavorites() {
  const list = allRecipes.filter((r) => favoriteIds.has(r.id));
  $('fav-results').replaceChildren(...list.map(makeCard));
  $('fav-status').textContent = list.length ? '' : 'Пока ничего нет. Нажмите ☆ на карточке рецепта.';
}

// ---------- Список покупок ----------
function renderShopping() {
  const ul = $('shop-list');
  ul.replaceChildren();
  shopping.forEach((it) => {
    const li = el('li', it.bought ? 'bought' : '');
    const cb = el('input');
    cb.type = 'checkbox';
    cb.checked = it.bought;
    cb.addEventListener('change', safe(() => shoppingAction('toggle', it.name)));
    const del = el('button', 'del', '×');
    del.type = 'button';
    del.title = 'Удалить';
    del.addEventListener('click', safe(() => shoppingAction('remove', it.name)));
    li.append(cb, el('span', 'name', it.name), del);
    ul.appendChild(li);
  });
  $('shop-empty').classList.toggle('hidden', shopping.length > 0);
  const left = shopping.filter((i) => !i.bought).length;
  $('shop-count').textContent = left ? '(' + left + ')' : '';
}

async function loadShopping() {
  shopping = (await api('GET', '/api/shopping')).items;
  renderShopping();
}

async function shoppingAction(action, name) {
  shopping = (await api('POST', '/api/shopping/' + action, { name })).items;
  renderShopping();
}

// Вызывается и со страницы, и из карточки рецепта
async function addToShopping(names) {
  const before = shopping.length;
  shopping = (await api('POST', '/api/shopping', { items: names })).items;
  renderShopping();
  const added = shopping.length - before;
  toast(added ? 'В список покупок добавлено: ' + added : 'Всё это уже в списке');
}

// ---------- Подключение событий ----------
$('add-btn').addEventListener('click', () => { addProducts($('product-input').value); $('product-input').value = ''; });
$('product-input').addEventListener('keydown', (e) => {
  if (e.key === 'Enter') { e.preventDefault(); $('add-btn').click(); }
});
$('search-btn').addEventListener('click', search);
document.querySelectorAll('.tab').forEach((b) => b.addEventListener('click', () => showTab(b.dataset.tab)));

$('shop-add').addEventListener('click', safe(async () => {
  const names = splitList($('shop-input').value);
  $('shop-input').value = '';
  if (names.length) await addToShopping(names);
}));
$('shop-input').addEventListener('keydown', (e) => { if (e.key === 'Enter') { e.preventDefault(); $('shop-add').click(); } });
$('shop-clear-bought').addEventListener('click', safe(async () => {
  shopping = (await api('POST', '/api/shopping/clear', { onlyBought: true })).items;
  renderShopping();
}));
$('shop-clear').addEventListener('click', safe(async () => {
  if (!shopping.length || !confirm('Очистить весь список покупок?')) return;
  shopping = (await api('POST', '/api/shopping/clear', {})).items;
  renderShopping();
}));
$('shop-copy').addEventListener('click', safe(async () => {
  const text = shopping.filter((i) => !i.bought).map((i) => '- ' + i.name).join('\n');
  if (!text) { toast('Список пуст'); return; }
  await navigator.clipboard.writeText(text);
  toast('Список скопирован');
}));

// Публичные функции для recipe-modal.js
window.isFavorite = (id) => favoriteIds.has(id);
window.toggleFavorite = safe(toggleFavorite);
window.addToShopping = safe(addToShopping);

// ---------- Старт ----------
loadCategories();
safe(async () => {
  allRecipes = await api('GET', '/api/recipes');
  await Promise.all([loadFavorites(), loadShopping()]);
})();
