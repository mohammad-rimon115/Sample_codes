# Bouncing Ball Animation using OpenGL GLUT

## Project Description

This project is an interactive **2D Bouncing Ball Animation** developed using the **C programming language and OpenGL GLUT**. The application simulates multiple colorful balls moving continuously within a graphics window. Each ball has its own position, velocity, and color, creating a dynamic real-time animation.
The balls automatically bounce when they reach the boundaries of the window. In addition to boundary collision, the project also implements **ball-to-ball collision detection and response**, making the animation more realistic and interactive. A dynamic glow effect is generated when collisions occur, providing a visually enhanced animation.
The project also includes an interactive lighting system. Users can toggle between **light mode and lights-out mode** using the Spacebar. Mouse controls are provided to adjust the speed of the balls, allowing users to slow down or speed up the animation. The project demonstrates fundamental concepts of computer graphics, including 2D geometric rendering, animation, collision detection, transparency, color blending, and user interaction.

## Features

* Real-time animation of multiple bouncing balls
* Automatic boundary collision detection
* Ball-to-ball collision detection and response
* Randomized initial ball positions and velocities
* Different colors for individual balls
* Dynamic glow effect during collisions
* Light mode and lights-out mode
* Interactive Spacebar control for lighting
* Left mouse button to decrease ball speed
* Right mouse button to increase ball speed
* Smooth continuous animation using GLUT timer functions
* Transparent glow and blending effects
* Resizable graphics window with maintained aspect ratio

## Technologies Used

* **C Programming Language**
* **OpenGL**
* **GLUT / FreeGLUT**
* OpenGL 2D Graphics
* Computer Graphics Concepts
* Collision Detection and Animation

## Requirements

* C/C++ Compiler
* OpenGL
* GLUT / FreeGLUT
* Code::Blocks or any compatible C/C++ IDE
* Properly configured OpenGL development environment

## How to Run

1. Install **Code::Blocks** or another compatible C/C++ IDE.
2. Install and configure **OpenGL** and **GLUT/FreeGLUT**.
3. Download or clone this repository.
4. Open the project/source code in the IDE.
5. Make sure the required OpenGL and GLUT libraries are properly linked.
6. Compile the source code.
7. Run the program.
8. A graphics window will appear showing the animated bouncing balls.

## Project Functionality

The program initializes multiple colorful balls with random positions and velocities and continuously updates their movement to create a real-time animation. When a ball reaches the boundary of the window, its direction is automatically reversed to create a bouncing effect. The program also detects collisions between balls and adjusts their velocities to simulate realistic 2D collisions, accompanied by a temporary glow effect.
The project includes two lighting modes that can be switched using the Spacebar. Users can also control the animation speed using the mouse, making the application interactive as well as visually dynamic.

## User Controls

| Input                  | Function                       |
| ---------------------- | ------------------------------ |
| **Spacebar**           | Toggle light / lights-out mode |
| **Left Mouse Button**  | Decrease ball speed            |
| **Right Mouse Button** | Increase ball speed            |
| **ESC**                | Exit the program               |

## Output

![Output](./output1.00.jpeg)


![alt text](Output2.jpeg)

The final output is an interactive OpenGL graphics window containing multiple colorful bouncing balls with collision effects, shadows, and dynamic lighting.

**Add screenshots or a GIF of the program output here.**

## Team Members

| Student ID    | Name             |
| ------------- | ---------------- |
| **233017712** | Rajesh Das       |
| **233030412** | Aditya Chowdhury |
| **233016912** | Mohammad Rimon   |

## Conclusion

This project provides a practical demonstration of fundamental **Computer Graphics and OpenGL programming concepts**. Through the implementation of multiple moving objects, collision detection, animation, lighting, transparency, and mouse/keyboard interaction, the project creates an engaging and interactive 2D graphics application.

## Author

Mohammad Rimon