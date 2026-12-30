---
title: "Puzzle Alarm Clock"
github: "https://github.com/Flakyranger/Puzzle-Alarm-Clock.git"
description: "A alarm clock that only turns off once a certain sequence is entered using 4 different colored keys. I'm building it to help me wake up earlier and learn PCB design and writing firmware for ESP32 boards."
created_at: "2026-12-22"
total_time: "14h 30m"
---

# December 22, 2026: Routed the PCB
<!-- fabricate:entry 7481 -->

> To start the project, I began by routing all the individual parts of the PCB together for the project. By following the guide, I quickly connected everything to where it belonged. After that I wired the pins from the ESP32 chip to their respective parts on the board and finished off by leaving custom silkscreen art in addition to 3D models for the Xiao Seed and buttons.

![](https://fabricate.hackclub-assets.com/e1b6c315d8be4766a709c01f98a0db172029215f7ba55536da8b814b320196c7/image-png/Screenshot%202026-12-22%20at%2010.48.51%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/5d8dda0cf542b0e5aaa451158c8b6e8de195c6ff1730f9399d8fa73e842387da/image-png/Screenshot%202026-12-22%20at%2010.48.45%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/0d0f959f5ac06aa359757704b48e7327e8ebdc963746e2c2b6ed790675d5bf79/image-png/Screenshot%202026-12-22%20at%2010.48.34%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/57cb4b1837d83a08473fc0c8d163e887bced06ed8fe9daec66ba9028b79a1fab/image-png/Screenshot%202026-12-22%20at%2010.25.05%E2%80%AFPM.png)

**Total time spent: 3h**

# December 23, 2026: Designed The Case
<!-- fabricate:entry 7588 -->

> Because I'm new to the modeling software, designing the case was by far the hardest part of this project. I had to restart multiple times due to improperly extruding surfaces without respect to the PCB board, ignoring the tolerance measurements, and not understanding how to use the context shape of the PCB. After much trial and error, I completed the case and even left a cool reminder for myself on the case once it's done ;3

![](https://fabricate.hackclub-assets.com/a503c476f7cef08c48d97ee9a46ca5832a46015ce6b202cdf26508d5898dbc0d/image-png/Screenshot%202026-12-23%20at%207.22.23%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/a85d4304b6fe1c121683d0f26c2c6997c03e404c0ad36ef53072867636d9f629/image-png/Screenshot%202026-12-23%20at%207.24.12%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/2b1d2dd9e0dc50050c0fd8f295b765ef6c52401c13c085af0074a31501dcf177/image-png/Screenshot%202026-12-23%20at%207.23.17%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/641b7bffdab23c02bb8bf85a10113ad5a683f03e09d62af13ff4e95efbc8c52e/image-png/Screenshot%202026-12-23%20at%207.22.47%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/bb9a195a45362f7722b68fb04ebb5481ca4d6791cb1591e311ee509828c4f012/image-png/Screenshot%202026-12-23%20at%207.23.07%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/0da87797195c8fd2def1e3e659caed861441034face574947f9ebdd7e386449b/image-png/Screenshot%202026-12-23%20at%207.22.39%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/ef1cc185ee7647bbc506274371a23e01cf6dac3b4b10ea617158f7221067a752/image-png/Screenshot%202026-12-23%20at%207.22.32%E2%80%AFPM.png)

**Total time spent: 7h**

# December 29, 2026: Coded the Firmware
<!-- fabricate:entry 8457 -->

> With the PCB board and case completed, the final part was writting the firmware for the alarm clock. I began by loading in other peoples code, the adafruit libaries to draw text and control the screen and wifi to calibrate the clock to the time zone. The setup loop was next, which would read the four buttons, store the current time and then check the alarm. Once the time reaches the alarm, startRinging runs and the combo of Keyboard Switch 3 1 4 2 must be pressed to stop it.

![](https://fabricate.hackclub-assets.com/805c7a12c935fd2c130fadcb6fd2d83d69c6cebfb1a63bcd135b07f70cb95f72/image-png/Screenshot%202026-12-29%20at%201.36.43%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/e061ae9ef8bd472d8625d04940abe2c11e70e524315b5ae410f058a4e2c5ada0/image-png/Screenshot%202026-12-29%20at%201.37.22%E2%80%AFPM.png)
![](https://fabricate.hackclub-assets.com/81449f6911843860a41b763b4e63d34a19ecbcc2d6008b05296acec5e37ae618/video-quicktime/Screen%20Recording%202026-12-29%20at%201.41.16%E2%80%AFPM.mov)

**Total time spent: 4h 30m**
