# Snake Game Implementation Using C++

## Abstract

This project presents the design and implementation of a classic Snake Game using the C++ programming language. The primary objective of this project is to apply fundamental programming concepts such as control structures, data handling, and real-time logic execution in a practical context. The game demonstrates how core principles of software development can be used to construct an interactive application.

---

## 1. Introduction

The Snake Game is a well-known arcade-style game that provides an excellent foundation for learning basic game mechanics and program structure. In this project, the game is implemented in C++ to reinforce understanding of procedural programming concepts, including loops, conditional statements, and state management.

This implementation serves as an academic exercise and is intended for educational purposes.

---

## 2. Objectives

The main objectives of this project are:

- To apply fundamental C++ programming concepts in a real-world application
- To understand and implement a continuous game loop
- To manage dynamic game states such as player movement, scoring, and collision handling
- To improve problem-solving and logical thinking skills through game development

---

## 3. Features

- Direction-based snake movement
- Randomized food generation
- Snake growth upon consuming food
- Score tracking
- Collision detection with walls and the snake body
- Game termination upon collision

---

## 4. Technologies Used

- **Programming Language:** C++
- **Development Environment:** Visual Studio Code
- **Target Platform:** Desktop environment

---

## 5. Project Structure

```
snake-game/
│
├── main.cpp        // Entry point and core game logic
├── Assets/         // Supporting assets (if applicable)
├── .vscode/        // IDE configuration files
└── README.md       // Project documentation
```

---

## 6. Methodology

The game logic is executed using a continuous loop that updates the game state at regular intervals. User input is processed to control the snake's movement, while collision detection logic ensures correct game termination conditions. Data structures are used to maintain the snake's body and track score progression.

---

## 7. How to Compile and Execute

### Step 1: Clone the Repository
```
git clone https://github.com/osaadevs/snake-game.git
```

### Step 2: Navigate to the Project Directory
```
cd snake-game
```

### Step 3: Compile the Source Code
```
g++ main.cpp -o snake
```

### Step 4: Execute the Program
```
./snake
```

> A compatible C++ compiler (such as GCC) must be installed prior to compilation.

---

## 8. Limitations and Future Enhancements

### Current Limitations
- Basic user interface
- No persistent score storage
- Limited graphical representation

### Proposed Enhancements
- Integration of a graphical library (e.g., SFML or SDL)
- Implementation of difficulty levels
- Persistent high-score system
- Sound effects and improved user interaction

---

## 9. Conclusion

This project successfully demonstrates the implementation of a classic Snake Game using C++. It fulfills its educational purpose by reinforcing core programming concepts and providing practical experience in software development and game logic design.

---

## 10. Author

**Osanda Senavirathna**  
GitHub: https://github.com/osaadevs

---

## 11. License

This project is developed for academic and educational purposes.
