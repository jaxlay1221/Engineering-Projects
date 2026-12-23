# Engineering Projects

Code from my personal projects involving imbedded devices, C++, and Python
I am a first-year Electrical Engineering student with a Minor in Computer Science at Quincy University
I have interests in the fields of Aerospace, energy production, and robotics

# Thrust Test Stand 

Description: This project gave me a low-cost method of performing thrust calculations on drone motors. I set out to learn soldering, sensors, batteries, and data acquisition. I really enjoyed combining the hardware and software designs into one system that worked unanimously to produce an outcome. This is the first part of this project. I intend to use the knowledge gained by this project to develop a test stand that measures rocket thrust.

![Thrust stand](Thrust_test/Images/Thrust_Stand_Labeled.jpg)

**Result:** 822 ± 15 g peak thrust (A2212/1000KV, 10×4.5 prop, 3S)
**Hardware/Software:** Arduino Uno, HX711, Python (pySerial), Excel, Arduino IDE, 3s Lipo, 1000KV Brushless DC Motor, 10x4.5 prop, 5kg load cell, Soldering kit, Jumper Wires
**Highlights:** ESC throttle calibration, averaged sampling, 3-run repeatability

[View project →](Thrust_test/)

</details>


# Arduino Analog Joystick Pong

Description: After completing this fundamental Arduino project, I wanted to put it to use for something more than printing a reading. This pong game displays directly on the serial monitor in the Arduino IDE. The analog joystick moves the paddle. This was a great project to teach me how to use readings from an input device in a complex manner. I relied on the assistance of AI to help me with code as this was different than any other project I have done before.

Features:
- Calibrates the center at the beginning of each run
- Creates a dead zone to avoid stick drift
- increases/decreases paddle speed based on joystick readings
- balls angle and speed varies by where the paddle hits it and how many times
- Keeps track of score and misses 

**Hardware:** Arduino UNO, analog joystick module (Y axis on A1, button on pin 7)

**To run:** upload `pong.ino`, open the Serial Monitor, and set it to 250000 baud.

# Q-learning Route Finder

Description: This is a worked example from the book _AI Crash Course_ by Hadelin De Ponteves. It was an eye-opening experience to me to see how Artificial Intelligence is applied in the real world. This example uses a matrix imported by numpy to simulate possible moves in a factory floor. The algorithm then navigates through the floorplan and finds the fastest way from a predetermined point to another. This is a 12-location map but can easily be expanded.

**Requires:** Python 3, NumPy

**To run:** `python route_finder.py`

# Interactive Reaction Tester for Engineering Day Demonstration

Description: I was tasked with making a presentation for our robotics and automation research lab for incoming students interested in engineering. I used this sketch to test the student's reaction time to an LED turning on. I used the internal clock of the Arduino to assign a random time before signaligh the LED to HIGH and then read the time it was on before receiving the input from a button. 

**Hardware:** Arduino UNO, LED, Buttons

**To Run:** upload 'Reaction_Tester.ino', open the Serial Monitor, and set it to 9600 baud. 

# Task Tracker App 

Description: After completing a few simpler GUI projects, I was fascinated by seeing my code get translated into a simple UI. Therefore, I wanted to build something practical and more complex. This task tracker allows users to input tasks and categorizes them into one of the three categories. It then keeps track of days until the task is due. This is my favorite software project I have done thus far due to how independent I was in the code using only minimal assistance with the JSON and Date Time portion. It is also something that I use from time to time.

Features:
- Three task lists: miscellaneous, room, and general
- Tasks can be set to repeat every set number of days
- Color shows status: green for upcoming, yellow for due today, red for overdue
- Saves tasks to a JSON file so they are still there after closing the app

**Requires:** Python 3 (Tkinter is included)

**To run:** `python task_tracker.py`

## Contact

[jaxlay9@gmail.com](mailto:jaxlay9@gmail.com) · [LinkedIn](https://www.linkedin.com/in/jaxonlay)
