document.addEventListener('DOMContentLoaded', () => {
  const form = document.querySelector('#reservation-form');
  if (form instanceof HTMLFormElement) {
    const dateInput = form.querySelector('#visit-date');
    const message = form.querySelector('.form-message');
    if (dateInput instanceof HTMLInputElement) {
      const today = new Date();
      const localToday = new Date(today.getTime() - today.getTimezoneOffset() * 60000).toISOString().slice(0, 10);
      dateInput.min = localToday;
    }

    form.addEventListener('submit', (event) => {
      event.preventDefault();
      if (!form.reportValidity()) return;
      const name = new FormData(form).get('name');
      if (message) message.textContent = `Thanks, ${name}! Your table request is ready. This demo doesn't send bookings.`;
      form.reset();
      if (dateInput instanceof HTMLInputElement) {
        const today = new Date();
        dateInput.min = new Date(today.getTime() - today.getTimezoneOffset() * 60000).toISOString().slice(0, 10);
      }
    });
  }
});
