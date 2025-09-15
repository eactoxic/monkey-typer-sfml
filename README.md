# Monkey Typer (C++ & SFML)

Monkey Typer is a simple **typing game** developed in **C++ using the SFML library**.  
Words appear on the screen and move across; the player must type them correctly before they reach the edge.

## 🎮 Features
- Adjustable **speed**, **font size**, and **difficulty**
- Multiple font options
- Score tracking and limited misses
- Restart option after Game Over

## 🕹️ How to Play
1. Launch the game.
2. Words will start appearing from the left side.
3. Type the word before it reaches the right edge of the screen.
4. Press **R** to restart after Game Over.
5. Use the menu to adjust:
   - [F] → Change font  
   - [↑/↓] → Adjust speed  
   - [PgUp/PgDn] → Change font size  
   - [←/→] → Change allowed misses  

## ⚙️ Requirements
- **C++17** or later
- [SFML 3](https://www.sfml-dev.org/) installed
- Fonts and `words.txt` included in the `assets/` folder

## 🚀 Build & Run
```bash
g++ main.cpp -o monkey -lsfml-graphics -lsfml-window -lsfml-system
./monkey
