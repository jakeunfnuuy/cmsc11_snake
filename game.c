#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*

okay so basically how it works is like this
the first index of board[] is for the y position (it makes more sense this way trust me)
the second index of the board[] is for the x position
the third index of the board[] is for what should be in that cell
right now, 0 means blank, 1 means wall, 2 means head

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

void printGameover(){
    int menuInput;
    while ((getchar()) != '\n');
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
            break;
    }
}

void snakeInput(){
    char userInput;
    printf("Please input your next move: ");
    scanf("%1c", &userInput);

    switch (userInput)
    {
    case 'a':
        board[snakeY][snakeX][2] = 0;
        snakeX = snakeX - 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
            return;
        }
        board[snakeY][snakeX][2] = 5;
        break;
    case 'd':
        board[snakeY][snakeX][2] = 0;
        snakeX = snakeX + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
            return;
        }
        board[snakeY][snakeX][2] = 5;
        break;
    case 's':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
            return;
        }
        board[snakeY][snakeX][2] = 5;
        break;
    case 'w':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY - 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            printGameover();
            return;
        }
        board[snakeY][snakeX][2] = 5;
        break;
    default:
        break;
    }

    clearConsole();
    printBoard();
    snakeInput();

}

void startGame(){

    // INITIALIZE

    snakeX = 1, snakeY = 1;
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
    return;
    
}

int main() {
    srand(time(NULL));
    int menuInput;
    clearConsole();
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
            return;
        default:
            break;
    }

    return 0;
}