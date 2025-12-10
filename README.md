# STM32_GameConsole
Game Console- STM32F103C8T6
A classic space shooter game running on STM32 microcontroller with ST7735 TFT display.

Features:
Control spaceship with 4-direction movement
Shoot bullets to destroy enemies
2 enemy types: Weak (1 HP) and Strong (3 HP)
Collect gems for bonus points
Score tracking with high score
Sound effects via buzzer
Auto difficulty increase every 20 seconds

Controls:
UP Button → Move up
DOWN Button → Move down
LEFT Button → Move left
RIGHT Button → Move right
FIRE Button → Shoot

Hardware Required:
STM32F103C8T6 (Blue Pill)
ST7735 TFT LCD (128x160)
5x Push buttons
1x Buzzer
Jumper wires

🔌 Pin Connections
ST7735 Display          STM32F103C8T6
────────────────────────────────────
VCC        →           3.3V
GND        →           GND
CS         →           PA4
RST        →           PB0
DC         →           PB1
SDA/MOSI   →           PA7 (SPI1)
SCK        →           PA5 (SPI1)

Buttons                STM32F103C8T6
────────────────────────────────────
BTN_UP     →           PB12
BTN_DOWN   →           PB13
BTN_LEFT   →           PB14
BTN_RIGHT  →           PB15
BTN_FIRE   →           PB11

Buzzer                 STM32F103C8T6
────────────────────────────────────
BEEPER     →           PB10
GND        →           GND
📐 Circuit Diagram
Show Image
⚙️ CubeMX Configuration
Clock Configuration
Set system clock to 64 MHz
<img width="802" height="476" alt="Screenshot 2025-12-09 112656" src="https://github.com/user-attachments/assets/147dd5c8-0ec3-41ba-a022-615834f30531" />

SPI1 Settings

Mode: Master
Data Size: 8 Bits
Prescaler: 8 (8 MHz)
Clock Polarity: Low
Clock Phase: 1 Edge

Show Image
GPIO Configuration
Show Image
Output Pins:

PA4 → TFT_CS
PB0 → TFT_RST
PB1 → TFT_DC
PB10 → BEEPER

Input Pins (Pull-up):

PB11 → BTN_FIRE
PB12 → BTN_UP
PB13 → BTN_DOWN
PB14 → BTN_LEFT
PB15 → BTN_RIGHT

🚀 How to Build

Clone this repo

bashgit clone https://github.com/yourusername/space-shooter-stm32.git

Open in STM32CubeIDE

File → Open Projects from File System
Select project folder


Build

Press Ctrl+B or click Build button


Flash to STM32

Connect ST-Link
Press F11 (Debug) or Ctrl+F11 (Run)



📷 Screenshots
Main Gameplay
Show Image
Enemy Types
Show Image
Game Over Screen
Show Image
🎯 Scoring System

Weak Enemy (destroyed): 10 points
Strong Enemy (hit): 5 points per hit
Strong Enemy (destroyed): +20 bonus points
Gem (shot): 50 points
Gem (collected): 100 points

📊 Game Mechanics
c#define PLAYER_SPEED 3       // 3 pixels per frame
#define BULLET_SPEED 6       // 6 pixels per frame
#define MAX_BULLETS 5        // Max 5 bullets on screen
#define COOLDOWN 300         // 300ms between shots
#define MAX_ESCAPED 5        // Game over if 5 enemies escape
Difficulty Levels:

Level 1 (0-19s): Slow spawn rate
Level 2 (20-39s): Faster spawn
Level 3 (40-59s): +0.5 speed
Level 4 (60-79s): +1 speed
Level 5 (80s+): Maximum difficulty

🐛 Troubleshooting
Display not working?

Check SPI connections (MOSI, SCK, CS)
Verify 3.3V power supply
Try slower SPI speed (prescaler 16)

Buttons not responding?

Check pull-up configuration
Verify button connections to GND
Test with multimeter

Buzzer not working?

Check PB10 connection
Test buzzer with 3.3V directly
Verify updateBuzzer() is called

📁 Project Structure
Space-Shooter-STM32/
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── st7735.h
│   │   └── fonts.h
│   └── Src/
│       ├── main.c
│       ├── st7735.c
│       └── fonts.c
├── images/
│   ├── gameplay.gif
│   ├── circuit_diagram.png
│   ├── cubemx_*.png
│   └── screenshot_*.jpg
├── videos/
│   └── demo.mp4
└── README.md
📝 License
MIT License - feel free to use for learning!
👨‍💻 Author
Your Name - GitHub
🙏 Credits

STMicroelectronics for HAL Library
ST7735 Library
