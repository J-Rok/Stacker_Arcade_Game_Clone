# Stacker Arcade Game Clone

A bare-metal version of the arcade game Stacker for the STM32L476RG (NUCLEO-L476RG board).
A platform of lights slides back and forth across an 8×8 LED matrix. Press the button to drop it
on top of the stack. Any part that hangs over the edge is cut off. Reach the top row to win.

The code writes to the microcontroller's registers directly. It does not use the ST HAL library.

**Authors:** Jordan Reighter, Jaemin Hwang, Angel Valencia

---

## Hardware

| Qty | Part | Notes |
|-----|------|-------|
| 1 | **NUCLEO-L476RG** board | STM32L476RG microcontroller with a built-in ST-LINK programmer |
| 1 | USB cable for the Nucleo | Mini-USB on most NUCLEO-L476RG boards. Used for power and uploading |
| 1 | **8×8 LED matrix module with a MAX7219 driver** | Connected over SPI |
| 1 | **16×2 character LCD with a PCF8574 I²C backpack** | The code expects I²C address `0x27` |
| 1 | Momentary push button (S1) | Starts the game and drops the platform |
| 1 | 10 kΩ resistor (R1) | Pull-down for the button |
| 1 | 54 nF capacitor (C1) | Across the button to smooth out switch bounce |
| 1 | 10 kΩ potentiometer (RV1) | Speed knob |
| — | Breadboard and jumper wires | |

### Wiring

![Wiring schematic](docs/images/schematic.webp)

| Nucleo pin | Connects to | Purpose |
|------------|-------------|---------|
| PA0 | Button S1 (other side to +5V), R1 to GND, C1 across S1 | Button input (interrupt EXTI0) |
| PA1 | Potentiometer RV1 wiper (ends to +3.3V and GND) | Speed knob (ADC1 channel 6) |
| PA5 | MAX7219 `CLK` | SPI1 clock |
| PA6 | MAX7219 `CS` | Matrix chip select |
| PA7 | MAX7219 `DIN` | SPI1 data |
| PB8 | LCD `SCL` | I²C1 clock |
| PB9 | LCD `SDA` | I²C1 data |
| 5V / GND | `VCC` / `GND` on the matrix and LCD | Power |

Optional: an LED with a resistor on **PB14** lights up when the startup self-check confirms the matrix
and LCD were set up correctly. PB1 and PB15 toggle during play and can be watched with a logic
analyzer for debugging.

---

## Software

- **STM32CubeIDE** (this project was made with version 2.2.0). Download it free from
  [st.com](https://www.st.com/en/development-tools/stm32cubeide.html). It includes the compiler and
  the ST-LINK driver, so you don't need to install anything else.
- **Git** (optional), to clone the repository. You can also download it as a ZIP from GitHub.

---

## How the game works

![Program flowchart](docs/images/flowchart.webp)

1. **Choose a speed.** After power-on, the LCD shows `Speed: N`. Turn the knob to set a speed boost
   from 0 to 85. A higher number makes the platform move faster from the start.
2. **Start.** Press the button. The LCD shows `Level: 1`, and a 3-light platform starts sliding
   back and forth along the bottom row. It turns around when it reaches either edge.
3. **Stack.** Press the button to drop the platform. Any lights that don't sit on top of the row
   below are cut off, so the platform gets narrower. The platform then moves up a row, the level
   goes up by one, and it moves 5% faster.
4. **Shrinking platform.** The platform also drops to 2 lights after level 3 and to 1 light after
   level 6, even if you've stacked perfectly.
5. **End of game.** If the platform misses the stack completely, the LCD shows `You Lose!!`. If you
   stack all the way to the top row, it shows `You Win!!`. Press the black RESET button on the Nucleo
   to play again.

### How the code is organized

| File | What it does |
|------|--------------|
| `Src/main.c` | Sets everything up, reads the speed knob, and runs the main game loop |
| `Src/modules/game_logic.c` | Button interrupt, stacking rules, lives, ADC, and the startup self-check |
| `Src/modules/led_matrix.c` | SPI setup and MAX7219 commands |
| `Src/modules/lcd.c` | I²C setup and LCD text and number printing |
| `Src/modules/delay.c` | SysTick timer that ticks every 1 ms, and `delay()` |
| `Src/modules/debug.c` | Debug output pins |
| `Inc/` | Header files for the modules above, plus `stm32l476_addr.h` with the register addresses |

---

## Opening and uploading with STM32CubeIDE

1. **Get the code.** Clone the repository:
   ```
   git clone https://github.com/J-Rok/Stacker_Arcade_Game_Clone.git
   ```
   Or, on GitHub, click **Code → Download ZIP** and unzip it.
2. **Open STM32CubeIDE.** Pick any folder as your workspace when it asks.
3. **Import the project.** Go to **File → Import… → General → Existing Projects into Workspace**,
   then click **Next**.
4. Next to **Select root directory**, click **Browse…** and choose the folder you cloned or
   unzipped (the one that contains `.project`). Make sure **Stacker_Game** is ticked in the
   Projects list, then click **Finish**.
5. **Build.** Select the project in the Project Explorer and click the **hammer** icon, or go to
   **Project → Build Project**. The Console should end with `Build Finished. 0 errors`.
6. **Connect the board.** Plug the Nucleo into your computer with the USB cable. The COM LED near
   the USB connector should light up.
7. **Upload and run.** Right-click the project and choose **Run As → STM32 C/C++ Application**,
   or click the green **Run** arrow. If a launch configuration window opens, keep the defaults and
   click **OK**. The IDE writes the program to the board and starts it.
   - If the IDE asks to update the ST-LINK firmware, let it, then try again.
   - To step through the code instead, use **Debug As → STM32 C/C++ Application**.
8. **Play.** The LCD should show `Speed:`. Set the knob and press the button to start.

### Troubleshooting

- **The LCD is blank or shows only blocks.** Turn the contrast screw on the back of the I²C
  backpack. Check that the backpack's address is `0x27`. Some use `0x3F`, which you can change
  with `LCD_ADDR` in `Inc/lcd.h`.
- **The matrix doesn't light up.** Check the `CLK`, `CS` and `DIN` wires, and that the module has
  5V power.
- **One button press counts as two.** Check that the 54 nF capacitor is across the button.
- **The IDE can't find the board.** Try another USB cable or port. Some cables only carry power,
  not data.
