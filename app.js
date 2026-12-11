'use strict';
(() => {
 const distance = document.getElementById('distance');
 const visible = document.getElementById('visible');
 const disabled = document.getElementById('disabled');
 let previous = 'Idle';
 function render() {
  const d = Number(distance.value);
  const radius = previous === 'Idle' ? 1800 : 2200;
  let state;
  let reason;
  if (disabled.checked) { state = 'Disabled'; reason = 'Beacon activated. Movement and sensing stop.'; }
  else if (!visible.checked) { state = 'Idle'; reason = 'Line of sight is blocked. No attack is allowed.'; }
  else if (d > radius) { state = 'Idle'; reason = 'Target is outside the current detection or loss radius.'; }
  else if (d <= 160) { state = 'Attack'; reason = 'Visible target in attack range. Damage uses a one-second cooldown.'; }
  else { state = 'Chase'; reason = d > 1800 ? 'Target retained inside the larger loss radius (hysteresis).' : 'Visible target within the detection radius.'; }
  previous = state;
  document.getElementById('distance-value').textContent = `${d} cm`;
  document.getElementById('decision').textContent = state.toUpperCase();
  document.getElementById('reason').textContent = reason;
  document.querySelectorAll('[data-state]').forEach(el => el.classList.toggle('active',el.dataset.state === state));
 }
 [distance,visible,disabled].forEach(el => el.addEventListener('input',render));
 document.getElementById('reset').addEventListener('click', () => { distance.value = '1000'; visible.checked = true; disabled.checked = false; previous = 'Idle'; render(); });
 render();
})();
