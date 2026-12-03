SNAKE GAME(Slither.io Solo)

This snake game is written within the terminal using C language using the ncurses library.

Authors: Ronny Verastegui and Jamir Freeman

How to complie and run:
gcc snake.c -o snake -lncurses
./snake

Controls 
- Arrow keys: steer the snake (it cannot turn straight back into itself)
- q: quit game

How the game works 
- The snake pit is 20 rows by 40 columns drawn inside a visible border
- The snake starts with 3 characters long in the middle of the pit and moves at fixed speed
- The food(@) appears at a random spot and eating grows the snake by one character and your score increases
- you win when the snakes lenths reacher half the perimeter of the border
- you lose if the snake runs into a wall or into itself

ROLES:
- Ronny Verastegui:Screen setup, pit border,Main game loop, and cleanup
- Jamir Snake setup and drawing, self-collision, food placement

