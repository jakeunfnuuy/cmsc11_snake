# CMSC 11 MACHINE PROJECT - Snake Game
### **Submitted by: Cristan Jake Domingo and Kali Ronquillo**

## Introduction
The following program is simpler version of the popular Nokia game: *Snake*. First introduced to the world as *Blockade* in 1976.

Upon running the compiled c file. The user is presented with a program that allows them to play a simpler version of *Snake*.

Upon running the executable. The user will be prompted with the main menu of the game. From there, the user can then select what to do next. Inputting the corresponding requested inputs will bring the user into different parts of the program. This includes: 

- Starting the game,
  - this will bring the user to initializing and playing the game, discussed in a later section
  
- Opening the instructions menu,
  - this brings the user into a separate screen for the instructions, teaching the user how the game is played, they will then be prompted to exit the screen and return to the main menu later
  
- Quitting the program.
  - this closes the program when the user decides to stop playing

### Starting the Game

When the user wishes to begin the game, they will first be prompted to select which mode the play the game on:

- **Mode A: Easy Mode**
  - The user will play a version of the game without any randomly generated obstacles.

- **Mode B: Difficult Mode**
  - The user will play a version of the game with randomly generated obstacles. 5 to 15 obstacles will be placed on the game space.

Upon the users selection for the game's mode, they will be further prompted the amount of 'food' they will be collecting in order to win the game. They are allowed to select from 1 to 10 pieces of food to collect.

Once the user has input their desired amount of food. The game receives both inputs for the game mode and food amount and initializes a play space depending on the settings the user input earlier. Once the play space is initialized, the user is presented with the play space and can now play the game.

### Playing the Game

This version of Snake doesn't have live inputs due to the limitations of C. So the gameplay loop resembles more of that of the movement seen in classic RPG games such as *Pokémon* and *Zelda*

The user is first shown the current state of the play space (or board). They are then prompted to input their next move. <br>
The input scheme follows the traditional scheme of first person PC games, that being the WASD scheme. Any inputs that are not in the WASD scheme will cause the game to not do anything upon receiving those inputs.<br>
The user is allowed to queue multiple moves at a time (e.g. inputting "ddsd" will move the snake twice to the right, down once, and the right again in one move).

Whenever the game receives input from the user. It checks if the snakes head will collide with the various objects present in the game.

- Moving into a wall or obstacle ends the game, and the user is presented with a game over screen which they can return to the main menu, or exit the program.
  
- Moving into a piece of food will consume it and spawn a new part of the body.

- Moving into the goal (created once all the food has been eaten) will end the game once all the snake's body parts have entered the goal.

- Moving into a blank space will simply move the snake head there.

Once the user reaches the win condition. They are given congratulations and prompted whether they'd like to play again or end the program. Bringing them back to the main menu if they choose to do the earlier.

## Data Structure

The game's heart lies in a singular integer 3D array variable called `board[15][15][3]`.

The first index refers to the Y position of the tile. The second index refers to the X position of the tile. The third index holds the data we will need to continuously access and change in order to make the game run.

- `board[][][0]` refers to the Y position of that tile

- `board[][][1]` refers to the X position of that tile

- `board[][][2]` refers to what is stored inside that tile, or what object is currently occupying that tile, it can be occupied by 6 things:
  - 0 stands for a blank, empty tile
  - 1 refers to the \# border blocks on the play space.
  - 2 refers to the B obstacle blocks that is added to the play space in difficult mode
  - 3 refers to the pieces of food the player needs to collect, shown as F
  - 4 refers to the end goal, shown as $
  - 5 refers to the snake head, shown as @
  - 6 and above refers to the snakes body pieces, shown as o
 
This idea is most visible in the `printBoard()` function.

        if (board[y][x][2] == 1) // if the value is 1, its a # border block
        {
                printf("# ");
        } else if (board[y][x][2] == 2){ // if the value is 2, its a B block
                printf("B ");
        } else if (board[y][x][2] == 3){ // if the value is 3, its an F food piece
                printf("F ");
        } else if (board[y][x][2] == 4){ // if the value is 4, its a $ goal
                printf("$ ");
        } else if (board[y][x][2] == 5){ // if the value is 5, its the @ snake head 
                printf("@ ");
        } else if (board[y][x][2] > 5){ // if the value is greater than 6, its the body parts of the snake
                printf("o ");
        } else if (board[y][x][2] == 0){ // if the value is 0, its empty
                printf("  ");
        }


