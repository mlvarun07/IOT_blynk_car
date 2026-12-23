document.addEventListener('DOMContentLoaded', () => {
  const buttons = document.querySelectorAll('.filter-button');
  const items = document.querySelectorAll('.menu-item');

  buttons.forEach((button) => {
    button.addEventListener('click', () => {
      const filter = button.getAttribute('data-filter');
      if (!filter) return;

      buttons.forEach((item) => {
        const selected = item === button;
        item.classList.toggle('active', selected);
        item.setAttribute('aria-pressed', String(selected));
      });

      items.forEach((item) => {
        item.hidden = filter !== 'all' && item.getAttribute('data-category') !== filter;
      });
    });
  });
});
