document.addEventListener('DOMContentLoaded', () => {
  const canvas = document.querySelector('#coffee-scene');
  if (!(canvas instanceof HTMLCanvasElement)) return;
  const context = canvas.getContext('2d');
  if (!context) return;

  const draw = () => {
    const ratio = window.devicePixelRatio || 1;
    const bounds = canvas.getBoundingClientRect();
    canvas.width = bounds.width * ratio;
    canvas.height = bounds.height * ratio;
    context.scale(ratio, ratio);
    const width = bounds.width;
    const height = bounds.height;
    const centerX = width * .52;
    const top = height * .32;

    context.clearRect(0, 0, width, height);
    context.save();
    context.translate(centerX, top);
    context.fillStyle = '#e9e0d1';
    context.strokeStyle = '#35473d';
    context.lineWidth = 1.25;
    context.beginPath();
    context.ellipse(0, height * .42, width * .4, height * .09, 0, 0, Math.PI * 2);
    context.fill();
    context.stroke();
    context.fillStyle = '#f5f0e7';
    context.beginPath();
    context.moveTo(-width * .3, height * .08);
    context.lineTo(width * .29, height * .08);
    context.lineTo(width * .24, height * .4);
    context.quadraticCurveTo(0, height * .53, -width * .25, height * .4);
    context.closePath();
    context.fill();
    context.stroke();
    context.beginPath();
    context.ellipse(0, height * .08, width * .3, height * .075, 0, 0, Math.PI * 2);
    context.fillStyle = '#c58863';
    context.fill();
    context.stroke();
    context.beginPath();
    context.ellipse(width * .31, height * .21, width * .12, height * .16, 0, -.9, Math.PI * 1.55);
    context.stroke();
    context.restore();
  };

  draw();
  window.addEventListener('resize', draw);
});
