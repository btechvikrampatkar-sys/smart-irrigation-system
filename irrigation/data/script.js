setInterval(() => {
  fetch('/soil')
    .then(r => r.text())
    .then(d => document.getElementById('soil').innerText = d + '%');

  fetch('/dht')
    .then(r => r.json())
    .then(d => {
      document.getElementById('temp').innerText = 'Temp: ' + d.temp;
      document.getElementById('hum').innerText = 'Humidity: ' + d.hum;
    });
}, 3000);
