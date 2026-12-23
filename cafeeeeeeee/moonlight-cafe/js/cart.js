(() => {
  const storageKey = 'moonlight-cafe-bag';

  const readBag = () => {
    try {
      const bag = JSON.parse(localStorage.getItem(storageKey) || '[]');
      return Array.isArray(bag) ? bag : [];
    } catch (error) {
      console.error('Unable to read the saved bag.', error);
      return [];
    }
  };

  const updateCount = () => {
    const total = readBag().reduce((sum, item) => sum + (Number(item.quantity) || 0), 0);
    document.querySelectorAll('.cart-count').forEach((count) => { count.textContent = String(total); });
  };

  document.addEventListener('DOMContentLoaded', () => {
    updateCount();
    document.addEventListener('click', (event) => {
      const button = event.target instanceof Element ? event.target.closest('.add-to-bag') : null;
      if (!button) return;

      const id = button.getAttribute('data-id');
      const name = button.getAttribute('data-name');
      const price = Number(button.getAttribute('data-price'));
      if (!id || !name || !Number.isFinite(price) || price < 0) {
        console.error('Cannot add menu item: its product details are invalid.');
        return;
      }

      const bag = readBag();
      const item = bag.find((entry) => entry.id === id);
      if (item) item.quantity = (Number(item.quantity) || 0) + 1;
      else bag.push({ id, name, price, quantity: 1 });

      try {
        localStorage.setItem(storageKey, JSON.stringify(bag));
      } catch (error) {
        console.error('Unable to save the bag.', error);
        const notice = document.querySelector('.bag-notice');
        if (notice) notice.textContent = 'Your browser could not save this item. Please check your storage settings.';
        return;
      }

      updateCount();
      const notice = document.querySelector('.bag-notice');
      if (notice) notice.textContent = `${name} added to your bag.`;
      button.querySelector('span').textContent = '✓';
      window.setTimeout(() => {
        const icon = button.querySelector('span');
        if (icon) icon.textContent = '+';
      }, 1100);
    });
  });
})();
