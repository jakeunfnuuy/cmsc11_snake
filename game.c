#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int board[15][15][3];
int snakeX, snakeY;

void printBoard(){
    for (int y = 0; y < 15; y++)
    {
        for (int x = 0; x < 15; x++)
        {
            if (board[y][x][2] == 1)
            {
                printf("X ");
            } else if (board[y][x][2] == 2){
                printf("0 ");
            } else{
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
    board[snakeY][snakeX][2] = 0;
    printf("Please input your next move: ");
    scanf("%1c", &userInput);
    if (userInput == 'a')
    {
        snakeX -= 1;
        board[snakeY][snakeX][2] = 2;
    } else if (userInput == 'd')
    {
        snakeX += 1;
        board[snakeY][snakeX + 1][2] = 2;
    } else if (userInput == 'w')
    {
        snakeY -= 1;
        board[snakeY][snakeX][2] = 2;
    } else if (userInput == 's')
    {
        snakeY += 1;
        board[snakeY][snakeX][2] = 2;
    }
    printf("\n\n");
    printBoard();
    goto game;
    return;
}

void startGame(){

    // INITIALIZE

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
    return;
    
}


int main() {
    srand(time(NULL));
    snakeY = rand()%16;
    snakeX = rand()%16;
    board[snakeY][snakeX][2] = 2; //set snake pos to here
    printf("Hello!\n");
    startGame();
    snakeInput();
    return 0;
}