# Robotics-Project-Smart-Rain-Responsive-Clothesline-System
Smart Rain-Responsive Clothesline System automatically protects laundry from rain and manages drying using Arduino, rain sensors, IR cloth counting, keypad input, motor driver, and LCD display. It ensures accurate cloth tracking, prevents overload, and reduces manual effort.

Short Description
Smart Rain-Responsive Clothesline System automatically protects laundry from rain and manages drying using Arduino, rain sensor, IR cloth counting, keypad input, motor driver, and LCD display. It ensures accurate cloth tracking, prevents overload, and reduces manual effort.


Purpose
The system is designed to automatically manage a clothesline based on weather conditions, protecting your laundry from rain and efficiently managing drying.

- 🌧️ Automatic operation : Moves clothes in/out depending on rain.  
- 🔢 User-defined control : Allows setting how many clothes are on the line.  
- 🛡️ Safe and precise : Uses sensors to count clothes and prevent overextension.  


Key Components
- Arduino Uno – main controller (brain).  
- Rain Sensor (HW-103) – detects rainfall.  
- IR Sensors – for cloth counting and limit detection.  
- L298N Motor Driver + DC Motor – moves clothesline in/out.  
- 4x4 Keypad – user inputs number of clothes (only using 1–6 keys).  
- 16x2 LCD with I²C module – shows system status and warnings.  
- Breadboard – distributes 5V and GND from Arduino to all modules.  


System Architecture
1. Inputs – (What the system collects) 
• Rain Sensor - Checks is it’s raining or not. 
• IR Sensor - Detect when clothes are moving in or out. 
• Keypad – User Types the number of clothes they hung outside. 
• LCD Display – Shows messages and feedback to the user. It takes inputs 
indirectly. 
2. Process (What happens inside Arduino) 
• Arduino reads all the sensor data. (Rain sensor, IR sensor, Keypad) 
• It checks the rain sensor to see if rain has started. 
• If raining, then motor pulls the clothesline inside (forward) 
• If no rain, then motor pushes the clothesline outside(reverse) 
• IR sensor counts the cloth count using debounce logic, it ignores false signals. 
• Arduino compares the number of clothes the user entered with the number it 
counted. 
• Motor is controlled smoothly using a delay methos. 
• Send commands to motor driver and updates LCD 
3. Outputs (What the system does) 
• Motor – Pulls the clothesline inside if it rains and pushes them back out 
when rain stops. 
• LCD Display – Shows count of the current number of clothes, number of 
clothes set and display a warning sign if clothes limit exceeds. 
• Serial Monitor – it prints debugging info and the count for testing.



Functionality

User Setup
- User enters cloth count on the keypad.  
- System validates input and displays confirmation on the LCD.  

Rain Detected
- Clothes are automatically pulled in.  
- Motor runs forward until set cloth count is reached.  
- IR sensor ensures accurate counting.  

Rain Stops
- Clothes are pushed back outside.  
- Motor runs in reverse until all clothes are redeployed.  

Safety Features
- Debouncing ensures accurate IR sensor readings.  
- Motor stop delay prevents abrupt stops.  
- Limit checks prevent overextension.  

Advantages
- Automatically protects clothes from sudden rain.  
- Reduces manual work.  
- Prevents overloading clothesline.  
- User-friendly interface (keypad + LCD).  
- Breadboard simplifies power distribution.  
- Expandable with IoT / home automation integration.  



Demo Video
Watch the video - https://drive.google.com/file/d/137ul6bCQCKfTiFLoLE43xEtOvPmoIbVE/view?usp=drive_link


Team Members
- Member 1  
- Member 2  
- Member 3  






