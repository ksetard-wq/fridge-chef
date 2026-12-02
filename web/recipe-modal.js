// Карточка рецепта: подсветка "есть / нет", шаги, избранное и список покупок.
(function () {
  const $ = (id) => document.getElementById(id);
  const modal = $('modal');

  function close() { modal.classList.add('hidden'); }
  function add(box, tag, text, cls) {
    const e = document.createElement(tag);
    if (cls) e.className = cls;
    if (text !== undefined) e.textContent = text;
    box.appendChild(e);
    return e;
  }

  window.openRecipe = function (r) {
    const box = $('modal-content');
    box.replaceChildren();

    add(box, 'h2', r.title);
    let metaText = r.categoryTitle + ' · ⏱ ' + r.minutes + ' мин';
    if (r.score !== undefined) metaText += ' · совпадение ' + Math.round(r.score * 100) + '%';
    add(box, 'p', metaText, 'meta');

    // Кнопки действий
    const actions = add(box, 'div', undefined, 'modal-actions');
    const star = add(actions, 'button', undefined, 'star');
    star.type = 'button';
    star.dataset.id = r.id;
    star.textContent = window.isFavorite(r.id) ? '★' : '☆';
    star.addEventListener('click', () => window.toggleFavorite(r.id));

    // Если есть данные поиска - докупаем только недостающее, иначе всё
    const toBuy = r.missing ? r.missing : r.ingredients;
    const cart = add(actions, 'button');
    cart.type = 'button';
    if (toBuy.length) {
      cart.textContent = r.missing ? '🛒 Добавить недостающее (' + toBuy.length + ')' : '🛒 Добавить все ингредиенты';
      cart.addEventListener('click', () => window.addToShopping(toBuy));
    } else {
      cart.textContent = '✅ Всё есть дома';
      cart.disabled = true;
    }

    // Ингредиенты с подсветкой
    const have = new Set(r.have || []);
    const ul = add(box, 'ul', undefined, 'ing-list');
    r.ingredients.forEach((name) => {
      const li = add(ul, 'li', name);
      if (r.have) li.className = have.has(name) ? 'have' : 'miss';
    });

    add(box, 'h3', 'Приготовление');
    const ol = add(box, 'ol');
    r.steps.forEach((s) => add(ol, 'li', s));

    modal.classList.remove('hidden');
  };

  $('modal-close').addEventListener('click', close);
  modal.addEventListener('click', (e) => { if (e.target === modal) close(); });
  document.addEventListener('keydown', (e) => { if (e.key === 'Escape') close(); });
})();
