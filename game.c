#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*

Machine Project 1 - Snake Game


*/

int main(void); // so we can use this later

char gameDiff;
int board[15][15][3];
int snakeBody[10][2];
int snakeX = 1, snakeY = 1;
int foodN = 0, snakeLength = 0, winState = 0;

void clearConsole(void) {
    printf("\033[1;1H\033[2J");
    fflush(stdout);
}

void printBoard(){

    /*
    
    this function prints the actual board of the game
    current legend:
    0 - blank
    1 - border block
    2 - difficult mode block
    3 - food
    4 - goal
    5 - snake head
    6+ - snake body
    
    */

    clearConsole();
    for (int y = 0; y < 15; y++)
    {
        for (int x = 0; x < 15; x++)
        {
            if (board[y][x][2] == 1)
            {
                printf("# ");
            } else if (board[y][x][2] == 2){
                printf("B ");
            } else if (board[y][x][2] == 3){
                printf("F ");
            } else if (board[y][x][2] == 4){
                printf("$ ");
            } else if (board[y][x][2] == 5){
                printf("@ ");
            } else if (board[y][x][2] >= 6){
                printf("o ");
            } else if (board[y][x][2] == 0){
                printf("  ");
            }
        }
        printf("\n");
    }

    if (foodN > 0)
    {
        printf("Food remaining: %d\n", foodN);
    } else if (foodN == 0)
    {
        printf("Reach the goal!\n");
    }
    
    
    return;
}

void printGameover(){
    int menuInput;
    gameOver:
    printf("\nGame over! Do you want to play again?");
    printf("\n[0] Yes");
    printf("\n[1] No\n");
    scanf("%1d", &menuInput);
    while ((getchar()) != '\n');

    switch (menuInput)
    {
        case 0:
            main();
            break;
        case 1:;
            return;
        default:
            clearConsole();
            printf("Invalid Input!\n");
            goto gameOver;
    }
}

void printWin(){
    int menuInput;
    gameClear:
    printf("\nCongratulations! You won! Do you want to play again?");
    printf("\n[0] Yes");
    printf("\n[1] No\n");
    scanf("%1d", &menuInput);
    while ((getchar()) != '\n');

    switch (menuInput)
    {
        case 0:
            main();
            break;
        case 1:;
            return;
        default:
            clearConsole();
            printf("Invalid Input!\n");
            goto gameClear;
    }
}

void snakeInput(){

    startInput:

    char userInput;
    int origX, origY;
    
    origX = snakeX, origY = snakeY;
    

    printf("Please input your next move: ");
    scanf("%1c", &userInput);
    while ((getchar()) != '\n');

    if (winState != 1){
        switch (userInput)
        {
        case 'A':
        case 'a':
            board[snakeY][snakeX][2] = 0;
            snakeX = snakeX - 1;
            break;
        case 'D':
        case 'd':
            board[snakeY][snakeX][2] = 0;
            snakeX = snakeX + 1;
            break;
        case 'S':
        case 's':
            board[snakeY][snakeX][2] = 0;
            snakeY = snakeY + 1;
            break;
        case 'W':
        case 'w':
            board[snakeY][snakeX][2] = 0;
            snakeY = snakeY - 1;
            break;
        default:
            printf("Invalid input!\n");
            break;
        }
    }

    // COLLISION LOGIC

    if (board[snakeY][snakeX][2] == 1 || board[snakeY][snakeX][2] == 2 || board[snakeY][snakeX][2] == 6) // if the thing you are running into is a block, die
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

    if (snakeLength >= 1) // if there are body parts, start tracking
    {
        for (int i = snakeLength; i >= 0; i--)
        {
            board[0][0][2] = 1; //patch the top left corner so that it remains a wall

            if (winState == 0)
            {
                board[7][14][2] = 1; //patch the exit tile on consecutive plays
            }

            if (i != 0)
            {
                if (snakeBody[i][0] != 0 && snakeBody[i][1] != 0 && i == snakeLength - 1)
                {
                    board[snakeBody[i][0]][snakeBody[i][1]][2] = 0;
                }

                snakeBody[i][1] = snakeBody[i - 1][1];
                snakeBody[i][0] = snakeBody[i - 1][0];

                board[snakeBody[i][0]][snakeBody[i][1]][2] = 6;

                
            } else {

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

    
    goto startInput;

}

void startGame(){

    // INITIALIZE

    snakeX = 1, snakeY = 1;
    snakeLength = 0;
    winState = 0;
    

    // blank slate, reset everything except the snake position

    for (int y = 0; y < 15; y++)
    {
        for (int x = 0; x < 15; x++)
        {
            board[y][x][0] = y; // the first value in the third index stands for the y value
            board[y][x][1] = x; // the second value in the third index stands for the x value
            if (y == 0 || y == 14 || x == 0 || x == 14)
            {
                board[y][x][2] = 1;
            } else
            {
                board[y][x][2] = 0;
            }
            
            
        }
    }

    // reset the snake body

    for (int i = 0; i < 10; i++)
    {
        snakeBody[i][0] = 0;
        snakeBody[i][1] = 0;
        snakeBody[i][2] = 0;
    }

    board[snakeY][snakeX][2] = 5; //set snake pos to here

    // SELECTING MODE DIFFICULTY

    clearConsole();
    selectMode:
    printf("[A] Easy: no extra obstacles to avoid!\n[B] Difficult: extra obstacles will be added!\n\nSelect your mode: ");
    scanf("%1c", &gameDiff);
    while ((getchar()) != '\n');
    clearConsole();
    switch (gameDiff)
    {
    case 'A':
    case 'a':
        printf("Easy mode selected!\n");
        break;

    case 'B':
    case 'b':
        printf("Difficult mode selected!\n");
        break;
    
    default:
        clearConsole();
        printf("Invalid input!\n");
        goto selectMode;
    }

    printf("Please select how much food to play with (from 1 to 10): ");
    selectFood:
    scanf("%d", &foodN);
    while ((getchar()) != '\n');
    if (foodN < 1 || foodN > 10)
    {
        clearConsole();
        printf("Please input a valid number from 1 to 10!: ");
        goto selectFood;
    }

    int tempY = 0, tempX = 0;

    for (int i = 0; i < foodN;)
    {
        tempX = rand() % 15;
        tempY = rand() % 15;

        switch (board[tempY][tempX][2])
        {
        case 0: // if the selected position is blank
            board[tempY][tempX][2] = 3; // this is a valid spot to place food
            i += 1; //successful adding, increment the for loop
            break;
        default:
            // do nothing
            break;
        }

    }

    if (gameDiff == 'B' || gameDiff == 'b') // if we are on hard mode, add obstacle blocks
    {

        // randomly select amount of blocks to spawn from 5 to 15
        int blockN = 0;
        while (blockN < 5 || blockN > 15) // if we generate a number not in 5 to 15, generate a new number until it does
        {
            blockN = rand() % 16;
        }
        

        for (int i = 0; i < blockN;)
        {
            tempX = rand() % 15;
            tempY = rand() % 15;

            switch (board[tempY][tempX][2])
            {
            case 0: // if the selected position is blank
                board[tempY][tempX][2] = 2; // this is a valid spot to place a block
                i += 1; //successful adding, increment the for loop
                break;
            default:
                // do nothing, dont increment the for loop
                break;
            }

        }
    }
    
    // game succesfully intialized, start printing the board and receiving input
    return;
    
}

int main() {
    srand(time(NULL)); // sets random seed
    int menuInput;
    clearConsole();
    mainMenu:
    printf("The Snake Game:\nChoose an option:");
    printf("\n[0] Start");
    printf("\n[1] Instructions");
    printf("\n[2] Quit\n");
    scanf("%1d", &menuInput);
    while ((getchar()) != '\n');

    switch (menuInput)
    {
        case 0:
            startGame();
            printBoard();
            snakeInput();
            break;
        case 1:
            clearConsole();
            printf("Input using your keyboard \"W, A, S, D\" to control the head of the snake.\nEat the food labeled F.\nAvoid the evil blocks labeled B.\nOnce you eat all the food, reach the goal labeled $ to win!\n\nInput anything to return to menu: ");
            scanf("%1d", &menuInput);
            while ((getchar()) != '\n');
            main();
            break;
        case 2:
            // end the program
            return 0;
        default:
            clearConsole();
            printf("Invalid Input!\n\n");
            goto mainMenu;
    }

    return 0;
}