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
The input scheme follows the traditional scheme of first person PC games, that being the WASD scheme. Any inputs that are not in the WASD scheme will cause the game to not do anything upon receiving those inputs.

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

The snake's body is defined by an integer 2D array variable called `snakeBody[15][2]`

The first index refers to which part of the body we are referring to. 0 being the part directly behind the head and so on. The maximum number is 15, as 10 is the maximum number of food that may spawn, and an additional 5 indexes were added to accomodate for overflow.

The second index refers to the position of each part. 
  - 0 refers to the Y position of that part
  - 1 refers to the X position of that part 

This array tells the board where to print the snake's body
  - `snakeBody[][0]` will be the index for `board[y][][]`

  - `snakeBody[][1]` will be the index for `board[][x][]`


## How does the program work?

### Program Flow

From double clicking the exe file to closing, the program follows this flowchart:

<img width="1920" height="1080" alt="flowchart1" src="https://github.com/user-attachments/assets/06b76f5c-4f2c-41d2-8f62-44ca331bd679"/>

### main()
The first function run in the program is `main()`. It simply greets the user and shows them the main menu. After which it prompts them for an input.

- Inputting 1 will bring the user to the instructions menu, where they will be taught how to play the game. Inputting anything after reading the text will return the user to the main menu.
- Inputting 2 will close the program immediately.
- Inputting 0 will start the initialization process of the game. And let the user start playing.

### startGame();

Before we talk about this function, we need to define some variables first. At the top of the file, you'll see these variables being defined.

    int snakeX = 1, snakeY = 1;
    int foodN = 0, snakeLength = 0, winState = 0;

- `snakeX` and `snakeY` are the position coordinates of the player, or the snake head, this will be repeatedly accessed and changed in order to actually 'move' the player on the grid
- `foodN` refers to the amount of food that will be collected in order to win the game, this is user-defined in the `startGame()` function, which you will see later
- `snakeLength` refers to the current amount of body parts the snake has, a certain block of code in `snakeInput()` will activate once the player has one body part or more
- `winState` refers to whether the snake head has already reached the final goal, in which once this variable is set to 1, the game is in a winstate and will process things differently in snakeInput()

The first part of `startGame()` follows this flow:

<img width="1920" height="1080" alt="flowchart2" src="https://github.com/user-attachments/assets/453f4871-8429-44e1-b97f-634ef6831713" />

First, we set the variables defined earlier to their default values. This way, the values of a previously played game don't go into the next game.

We then prompt the user of which mode they'd like to play, then store their input in gameDiff. Depending whether gameDiff is 'A' or 'B' will activate or deactivate certain blocks later seen in gameStart().

After that, we need to return the play space into a blank state. Using a for loop, we go through every tile on the play space. If the tile is located on the border of the play space. We mark it as so by setting its `board[y][x][2]` value to 1, representing a border tile. If its not on the border, we empty that tile.

We now need to reset the values in `snakeBody[]`, not doing this will cause snake body parts from a previous game to spawn into a new game.

<img width="1920" height="1080" alt="flowchart2 5" src="https://github.com/user-attachments/assets/84713ebf-29cd-46bd-a031-62a3d3d64841" />

Using a simple for loop, we reset every value in this array to 0.

Placing food on the play space follows this flow.

<img width="1920" height="1080" alt="flowchart3" src="https://github.com/user-attachments/assets/c7ff081e-7c2f-4b0c-8925-05fb9e632141" />

We first prompt the user to give us an amount of food they'd like to play the game with, then store that input in foodN. <br>
We use a for loop to add pieces of food on the play space. First, we select a random spot on the play space. We check the tile if it is a valid spot to place a piece of food where `board[y][x][2] == 0`, or its empty.
- if its empty, we place food on that tile, since we successfully added a piece of food, we increment i by one.
- if something occupies that tile already, we do nothing, i is not incremented since we failed to place a piece of food.
Once `i` is equal to `foodN`, we stop the process of adding food.

Depending on the game mode the user selected, the program may or may not go through the process of adding B obstacle blocks to the play space as well.<br>
If the user has selected mode A, we skip this process. If the user has selected mode B, we go through with adding B obstacle blocks.

<img width="1920" height="1080" alt="flowchart4" src="https://github.com/user-attachments/assets/3a05dff5-3688-43b1-8197-b97f4ae33643" />

We first continuously generate a random number of blocks to place on the play space (`blockN`) until its between 5 and 15. We then follow the same process as placing food.<br>
First, we select a random spot on the play space. We check the tile if it is a valid spot to place an obstacle where `board[y][x][2] == 0`, or its empty.
- if its empty, we place an obstacle on that tile, since we successfully added an obstacle, we increment i by one.
- if something occupies that tile already, we do nothing, i is not incremented since we failed to place an obstacle.
Once `i` is equal to `blockN`, we stop the process of adding obstacles.

At this point of the program, the play space is ready, and simply needs to be read and printed by the program in order for the user to start playing. We move on to the next function in the process:

### printBoard()

The `printBoard()` function does what it's called, it prints the current state of the play space on the console for the user to view. This is done by going through every tile on the play space and reading what object should be printed.

<img width="1920" height="1080" alt="flowchart5" src="https://github.com/user-attachments/assets/7fcb8e14-3904-4fc8-aa0e-fb6ec5121b53" />

Following the same for loop as initializing the board, we look at every tile individually. We select what to print based on a switch case statement. Then once all of the objects in the row are printed, we move on to the next row. This goes on until we print the entire board.

    for (int y = 0; y < 15; y++)
        {
            for (int x = 0; x < 15; x++)
            {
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
            }
            printf("\n");
        }

After that, we simply tell the user how much food is still on the board. Once that reaches zero, we tell the user to reach the exit goal.

The board has been printed, the player can see the play space, and now, it's time to start receiving inputs.

### snakeInput()

This function continuously repeats itself until the player reaches a lose state or winstate, that being `printWin()` or `printGameover`.

Lets look at the top of the function:

    startInput:

    char userInput;
    int origX, origY;
    
    origX = snakeX, origY = snakeY;

`startInput` is a label, and using `goto`, we will return to this point of the function every time we receive input from the user. Or in layman's terms, a turn of the game has passed. `return` is only ever called once we reach a lose state or win state, again, that being `printWin()` or `printGameover`.

`userInput` is the input of the user for this move, and will be read to decide which direction to move the snake head towards. this will be seen in a switch case statement later.
`origX` and `origY` are saved as the original position of the snake head before the user input is processed. Or, just where the head was before it moved in this turn. We need this value to track the snake body, explained later.

This next block of code is the game's input handler:

    printf("Please input your next move: ");
        scanf("%1c", &userInput);
        while ((getchar()) != '\n');

    if (winState != 1){
        switch (userInput)
        {
        case 'A':
        case 'a':
            board[snakeY][snakeX][2] = 0;
            snakeX = snakeX - 1; // move the snake head to the left
            break;
        case 'D':
        case 'd':
            board[snakeY][snakeX][2] = 0;
            snakeX = snakeX + 1; // move the snake head to the right
            
            break;
        case 'S':
        case 's':
            board[snakeY][snakeX][2] = 0;
            snakeY = snakeY + 1; // move the snake head down
            break;
        case 'W':
        case 'w':
            board[snakeY][snakeX][2] = 0;
            snakeY = snakeY - 1; // move the snake head up
            break;
        default:
            break;
        }
    }

In this block of code, we prompt the user for their next move. Following the WASD scheme, we use a switch case to modify the value of `snakeX` and `snakeY`.<br>
Note: for moving up and down, remember that in this version of snake, Y increases going downwards. Hence, why we increase `snakeY` to go down, and decrease `snakeY` to go up.

The next block of code is our collision logic, this checks what the snake head is actually moving towards, and whether we should end the game, or do something else.

    // COLLISION LOGIC

    if (board[snakeY][snakeX][2] == 1 || board[snakeY][snakeX][2] == 2 || board[snakeY][snakeX][2] == 6) // if the thing you are running into is a block or snake body, die
        {
            printGameover();
            return;
    } else if (board[snakeY][snakeX][2] == 3) // if you are running into food, eat it
    {
            foodN -= 1;
            snakeLength += 1;
    } else if (board[snakeY][snakeX][2] == 4) // if you are running into the goal, activate the winstate
    {
            winState = 1;
    }

- Running into a border tile, a B obstacle tile, or tile occupied by the snake's body. We stop looping `snakeInput()` and end the game with a loss.

- Running into a piece of food consumes it, and increases `snakeLength` by one, spawning a new body part, and bringing the user closer to the win state.

- Running into the end goal (created once the user has eaten all the food) will activate the win state, and the game will stop reading inputs from the user and start behaving differently.

The next block of code tracks the body parts of the snake.

    if (snakeLength >= 1) // if there are body parts, start tracking, if not, dont run anything here
    {
        for (int i = snakeLength; i >= 0; i--) // do this for every available body part
        {
            board[0][0][2] = 1;
            if (i != 0) // the other body parts
            {
                if (snakeBody[i][0] != 0 && snakeBody[i][1] != 0 && i == snakeLength - 1)
                {
                    board[snakeBody[i][0]][snakeBody[i][1]][2] = 0;
                }

                snakeBody[i][1] = snakeBody[i - 1][1];
                snakeBody[i][0] = snakeBody[i - 1][0];

                board[snakeBody[i][0]][snakeBody[i][1]][2] = 6;

                
            } else { // the body part closest to the head

                if (snakeBody[0][0] != 0 && snakeBody[0][1] != 0 && i == snakeLength - 1)
                {
                    board[snakeBody[0][0]][snakeBody[0][1]][2] = 0;
                }

                snakeBody[0][1] = origX;
                snakeBody[0][0] = origY;
                
                board[snakeBody[0][0]][snakeBody[0][1]][2] = 6;

                
            }
        }
    }

This loop runs as many times as there are body parts, determined by the variable called `snakeLength` which updates every time a food is eaten. If `snakeLength < 1`, meaning there are no body parts behind the head, the loop will not start, since there is nothing to move. 

- After inputting a direction, the program finds the position of the tail part and makes that tile blank. This is to make sure the body remains the length that it's supposed to be and doesn't leave behind a trail.

- The body is updated one part at a time from the tail to the front. For each part, it copies the position of the part in front of it, and then moves to that position.

- A separate condition is made for the part directly behind the head. This is where the values `origX` and `origY` are used

The next block of code handles what happens once the user reaches the endstate:

    if (foodN == 0) // if the food is all eaten, create the goal
        {
            board[7][14][2] = 4;
        }
    
    if (winState == 0) // if the winstate hasnt been reached yet, continue drawing the head
    {
        board[snakeY][snakeX][2] = 5;
        clearConsole();
        printBoard();
    } else if (winState == 1) // if the winstate has been activated, stop drawing the head
    {
        clearConsole();
        printBoard();

        int remainingBody = 0;
        // scan every tile if there are body parts
        for (int y = 0; y < 15; y++)
        {
            for (int x = 0; x < 15; x++)
            {
                if (board[y][x][2] == 6)
                {
                    remainingBody += 1;
                }
                
            }
            
        }

        if (remainingBody == 0) // if no body parts are left on the board
        {
            printWin();
            return;
        }

        // printf("Remaining Body = %d", remainingBody);
    }

Once all the food on the board has been eaten, the end goal spawns, and the user can activate the win state.

If the win state has not been reached yet, we continue receiving inputs for the snake head, and continue drawing it on the board.

Once the win state has been reached, we stop receiving inputs for the snake head, and we dont draw it on the board. At this point, the game becomes a slideshow before it presents with the congratulations screen.<br>
To actually be presented with the win screen, all the body parts of the snake must have passed through the end goal. Another way to think about it is that the user wins once the eat all the food, and there are no snake body parts visible on the board anymore.<br>
To check for this, we scan the entire board for snake body parts. This is done by using the same for loop for initializing. If we scan a tile with a snake body part, we increment `remainingBody` by one. `remainingBody` is the amount of body parts that have not passed through the end goal yet.

    if (remainingBody == 0) // if no body parts are left on the board
    {
        printWin();
        return;
    }

If we can no longer scan any snake body parts on the board, it means that the whole snake has moved through the end goal, and we can now end the game.


## Error handling

The program accounts for invalid inputs, does not have case sensitive input variables, and accounts for excess digits for `scanf()`

- There are four menu screens: `mainMenu:`, `selectMode:`, `printGameover()`, and `printWin()`. These present a list of options from the user to choose from with each option assigned a specific number or character checked by a switch block. In the default case for all of those switch blocks is `printf("Invalid Input!\n");`, and then prompts the user again before proceeding.

- In both `selectMode:` and `snakeInput()`, both uppercase and lowercase characters will be considered. This is achieved by stacking switch cases like so:

      case 'a':
      case 'A':
          //block of code goes here;

- In C, excess digits for `scanf()` are not trashed. They are instead queued for the next `scanf()` call. This could cause unintended results should the user type multiple characters before pressing enter. To fix this, an extra line is added after every `scanf()` call, which is a while loop that does nothing for every character typed in before pressing the enter key which C reads as \n. It essentially flushes whatever excess input was made so that it doesn't get queued.

      while ((getchar()) != '\n');

## Compiling - Application Manual

The following instructions assumes the user has already installed both GCC and Visual Studio Code.

On Windows:
- Assume the C/C++ extension for VSC is installed
1. In VSC, open a folder with `game.c` in it
2. At the top right corner, click the debug button and select `C/C++: gcc.exe build and debug active file`

On macOS:
1. In VSC, open a folder with `game.c` in it
2. Open a terminal and type the following lines:
    gcc -o game game.c
    ./game

## Contributions

**Cristan Jake Domingo:**
- Foundation for the functions and arrays
- Difficulty, Food, and Win menus
- Snake head movement
- Foundation for the snake body movement
- Wrote instructions
- Wrote half the documentation, made flowcharts, and took screenshots
- Some of the debugging/playtesting

**Kali Ronquillo:**
- Logic for collision
- Fixed and polished logic for snake body movement
- Start and Gameover menus
- Wrote half the documention
- Most of the debugging/playtesting

---

*This project was submitted on November 30, 2026*<br>
*You made it to the end! Thanks for reading :3*
