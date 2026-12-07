# Simon-Says
Simon Says Project for COMP 120

## Tinker CAD Demo:
https://www.tinkercad.com/things/6QMjHF2bg5V-frantic-crift/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=6nfiZjsISYMJxeMn8RkCPAh609n4iHnIJisQoFOvTjM

## Finished Product:
![Finished Prototype](media/FullAssembly.png)

## Project Overview
The objective of this project was to create and program a circuit that would test your memory and listening skills. This classic game is Simon Says, the circuit LED's show you a sequence, and you simply need to click the buttons in order to match the sequence. Seems easy. We took this a little further. We added an exponential decay to the time the LED is on, in addition to the increased terms in the sequence. This makes the game really hard (good luck getting past level 10!). In addition we added a physical housing to the project as the presentation/wiring of our raw circuit really wasn't a good environment to play a memory game.

## Key Features:

- Randomized sequence generation
- Progressive sequence length
- Exponential difficulty progression with a minimum illumination time of 100 ms
- Audio-visual feedback
- Button debouncing
- Input timeout detection
- Simultaneous button press detection
- Custom 3D-printed enclosure

---

## Circuit Design:

The electronic circuit was designed using Tinkercad before physical implementation. The Arduino serves as the central controller, managing sequence generation, input detection from the buttons, LED timing, and audio feedback through the piezo.

### Circuit:

![Circuit Schematic](media/TinkerCAD_Circut.png)

### Pin Assignments:

| Component | Arduino Pin | Function |
| :--- | :---: | :--- |
| Left LED | 8 | Visual output |
| Right LED | 9 | Visual output |
| Left button | 2 | Player input |
| Right button | 3 | Player input |
| Piezo | 13 | Audio feedback |

We designed the circuit so that the buttons utilize the Arduino's internal pull up resistors.

---

### Game Logic

1. Setup the Arduino.
2. Generate a randomized sequence (0 or 1).
3. Display the sequence using the LEDs.
4. Wait and receive players input.
5. Compare player input against the stored sequence using arrays breaking the loop when the player enters the wrong input.
6. Increase the difficulty if the sequence is reproduced correctly by adding a step and exponentially decreasing the illumination time.
7. End the game if an incorrect input or timeout occurs.

### Algorithm Flowchart:

![Algorithm Flowchart](media/Flowchart.png)

### Exponential Decay Mode:
![MATLAB_Decay](media/MATLAB_DecayModel.png)

## Housing Creation:

Due to the messy nature of the circut and its wiring, we decided to make a nice presentable exterior housing for the Arduino circuit. The microcontroller sits on the bottom with ports on the side so it can be plugged into a computer without obstruction. The breadboard and components sit above the controller with ports to display the LED's and ports that give the player access to the buttons.

### Assembly Images:
---
![AssemblyProcess](media/AssemblyProcess.png)
![AssemblyProcess2](media/AssemblyProcess2.png)
![FullAssembly](media/FullAssembly.png)
