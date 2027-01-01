# Hacker_Calc
A basic calculator made on a custom PCB and powered by a Waveshare RP2040 Zero! Battery-powered with a lipo, coded in C++, full scientific calculator capabilities + graphing!

![The HackerCalc V6.0!](Assets/V6.JPG)

The OLED is for displaying what you wrote and the answer (duh), the buttons execute actions, and the switches set the operation.

# ASSEMBLY

Check out the BOM for the individual components w/ links, but here's a recap: in total it's gonna cost you $12.93 with a battery, but only $7.06 if you'd like to play around with it plugged-in. You're gonna need a WaveShare RP2040 Zero, fifteen 5x5mm pushbuttons, five slide switches, a 128x64 OLED display, and HackerCalc's custom PCB. Take a lookie at the image above for an idea of the final result! PS: make sure your OLED uses a SSD1306 driver!

- Solder the Waveshare RP2040 Zero devboard onto the back of the PCB.
- Trim the devboard's protruding pin headers down on the front face of the PCB.
- Solder the 128x64 OLED onto the front of the PCB.
- Solder the buttons and switches onto the front of the PCB.
- (Battery-only) Solder the 2mm JST-PH socket onto the front of the PCB.
- (Battery-only) Solder the battery's wires onto the protruding pins of the socket, on the back of the PCB. The GND pin is the one closer to the top of the board. DO NOT MIX UP THE + AND - PINS!!! 
- (Battery-only + optional) Solder two male JST connectors together (back to back, in parallel) to make a charger!

Print out the V6.0 case using the .step file in the STEP Files folder, and use a dab of hot glue to secure the PCB in place.

Download main.cpp and the SSD1306 drivers from the V6.0 Code folder, make a project with VS code's Pico extension, move the files into your project's folder, compile, and upload to the RP2040! Enjoy using your HackerCalc!

# USE

Here is a diagram of the HackerCalc's button layout:

|   |   |   |       |         |
| - | - | - | ----- | ------- |
| 1 | 2 | 3 | Alpha | Execute |
| 4 | 5 | 6 | Beta  | Help    |
| 7 | 8 | 9 | 0     | Clear   |

Below are two charts showing operation inputs for the Alpha and Beta buttons. The TLSW means "top left switch", TR = top right, BL = bottom left, and BR = bottom right. 

Alpha operation inputs:

|   |   |   |       |         |
| - | - | - | ----- | ------- |
|      | TLSW | TRSW | BLSW | BRSW |
| UP   | +    | ^    | -    | .    |
| DOWN | *    | ROOT | /    | ()   |

Beta operation inputs:

|   |   |   |       |         |
| - | - | - | ----- | ------- |
|      | TLSW | TRSW | BLSW | BRSW |
| UP   | X    | SIN  | LOG  | TAN  |
| DOWN | ANS  | COS  | !    | Pi   |

Flick the appropriate switch to the appropriate position (if it's already in the appropriate position, flick it to the wrong position and back again), and press the appropriate button to input the operation you want. If you find yourself having trouble memorizing all of these inputs, you can quickly press the "help" button (very right column of middle row) while typing to refer to a quick cheat sheet. 

# PICTURES

Some pictures of the HackerCalc!

![HackerCalc doing a very basic operation](Assets/V6C.JPG)
HackerCalc performing 13 * 12

![HackerCalc's graphing function](Assets/V6X.JPG)
HackerCalc graphing y = x

![HackerCalc graphing y = x^2](Assets/V6XE2.JPG)
HackerCalc graphing y = x^2

# AI USE

AI was used to debug. 
