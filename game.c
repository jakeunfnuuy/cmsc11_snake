#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*

okay so basically how it works is like this
the first index of board[] is for the y position (it makes more sense this way trust me)
the second index of the board[] is for the x position
the third index of the board[] is for what should be in that cell
right now, 0 means blank, 1 means wall, 2 means head

u said add a comment i hope this works...

*/

int board[15][15][3];
int snakeX = 1, snakeY = 1;

void clearConsole(void) {
    printf("\033[1;1H\033[2J");
    fflush(stdout);
}

void printBoard(){
    for (int y = 0; y < 15; y++)
    {
        for (int x = 0; x < 15; x++)
        {
            if (board[y][x][2] == 1)
            {
                printf("# ");
            } else if (board[y][x][2] == 5){
                printf("@ ");
            } else if (board[y][x][2] == 0){
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("\n");
    return;
}

void snakeInput(){
    char userInput;
    game:
    printf("Please input your next move: ");
    scanf("%1c", &userInput);

    switch (userInput)
    {
    case 'a':
        board[snakeY][snakeX][2] = 0;
        snakeX = snakeX - 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            goto die;
        }
        board[snakeY][snakeX][2] = 4;
        break;
    case 'd':
        board[snakeY][snakeX][2] = 0;
        snakeX = snakeX + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
        }
        board[snakeY][snakeX][2] = 4;
        break;
    case 's':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
        }
        board[snakeY][snakeX][2] = 5;
        break;
    case 'w':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY - 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover;
        }
        board[snakeY][snakeX][2] = 5;
        break;
    default:
        break;
    }

    clearConsole();
    printBoard();
    goto game;

    die:
    clearConsole();
    printf("Stupid fuck you hit a wall\nTry again?\n\n");
    return;
}

void startGame(){

    // INITIALIZE

    int snakeX = 1, snakeY = 1;
    board[snakeY][snakeX][2] = 5; //set snake pos to here

    for (int y = 0; y < 15; y++)
    {
        for (int x = 0; x < 15; x++)
        {
            board[y][x][0] = y;
            board[y][x][1] = x;
            if (y == 0 || y == 14 || x == 0 || x == 14)
            {
                board[y][x][2] = 1;
            }
            
        }
    }
    printBoard();
    snakeInput();
    return;
    
}

void printMenu(){
    int menuInput;
    printf("The Snake Game:\nChoose an option:");
    menu:
    printf("\n[0] Start");
    printf("\n[1] Instructions");
    printf("\n[2] Quit\n");
    scanf("%1d", &menuInput);

    switch (menuInput)
    {
        case 0:
            startGame();
            break;
        case 1:
            clearConsole();
            printf("Input using your keyboard \"W, A, S, D\" to control the head of the snake.\nEat the food labeled F.\nAvoid the evil blocks labeled B.\n Once you eat all the food, reach the goal labeled $ to win!\n");
            break;
        case 2:
            return;
        default:
            break;
    }
        goto menu;

    return;
}

void printGameover(){
    int menuInput;
    printf("Game over! Do you want to play again?");
    printf("\n[0] Yes");
    printf("\n[1] No\n");
    scanf("%1d", &menuInput);

    switch (menuInput)
    {
        case 0:
            printMenu();
            break;
        case 1:;
            return;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    printMenu();
    return 0;
}