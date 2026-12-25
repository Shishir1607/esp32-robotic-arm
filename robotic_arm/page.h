// The control page served by the ESP32.
#pragma once

const char HTML_PAGE[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <title>ESP32 Arm Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial, sans-serif; background: #2c3e50; color: #ecf0f1; text-align: center; padding: 20px; }
    h1 { color: #3498db; }
    .joint { margin-bottom: 20px; }
    .label { font-size: 1.2em; margin-bottom: 10px; text-transform: capitalize; }
    .value { color: #e67e22; font-weight: bold; }
    .row { display: flex; align-items: center; justify-content: space-between; width: 95%; max-width: 600px; margin: auto; }
    .slider { -webkit-appearance: none; appearance: none; width: 70%; height: 25px; background: #34495e; border-radius: 12px; outline: none; }
    .slider::-webkit-slider-thumb { -webkit-appearance: none; width: 35px; height: 35px; background: #3498db; border-radius: 50%; cursor: pointer; }
    .slider::-moz-range-thumb { width: 35px; height: 35px; background: #3498db; border-radius: 50%; cursor: pointer; }
    .btn { width: 45px; height: 45px; font-size: 2em; line-height: 40px; font-weight: bold; color: #fff; background: #3498db; border: none; border-radius: 50%; cursor: pointer; user-select: none; touch-action: manipulation; }
    .btn:active { background: #2980b9; }
  </style>
</head>
<body>
  <h1>Robotic Arm Control</h1>
  <div id="joints"></div>

  <script>
    const STEP = 1; // degrees per button press

    ["base", "shoulder", "elbow", "wrist", "gripper"].forEach(function (name) {
      const box = document.createElement("div");
      box.className = "joint";
      box.innerHTML =
        '<div class="label">' + name + ': <span class="value">90</span></div>' +
        '<div class="row">' +
        '<button class="btn" data-step="-1" aria-label="Decrease ' + name + '">-</button>' +
        '<input type="range" min="0" max="180" value="90" class="slider" aria-label="' + name + '">' +
        '<button class="btn" data-step="1" aria-label="Increase ' + name + '">+</button>' +
        '</div>';
      document.getElementById("joints").appendChild(box);

      const slider = box.querySelector("input");
      const value = box.querySelector(".value");

      function send() {
        value.textContent = slider.value;
        fetch("/update?servo=" + name + "&value=" + slider.value);
      }

      slider.addEventListener("input", send);

      box.querySelectorAll("button").forEach(function (button) {
        // "click" fires once for both mouse and touch.
        button.addEventListener("click", function () {
          slider.value = Number(slider.value) + STEP * Number(button.dataset.step);
          send();
        });
      });
    });
  </script>
</body>
</html>
)=====";
