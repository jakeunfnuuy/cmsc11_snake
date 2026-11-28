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
int snakeX = 5, snakeY = 7;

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
                printf("X ");
            } else if (board[y][x][2] == 2){
                printf("0 ");
            } else if (board[y][x][2] == 0){
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("\n");
    return;
}

<<<<<<< HEAD
void printMenu(){
    int menuInput;
    menu:
    printf("SNAKE");
    printf("\n[0] Start");
    printf("\n[1] Instructions");
    printf("\n[2] Quit");
    scanf("%d", &menuInput);

    switch (menuInput)
    {
        case 0:
            startGame();
            break;
        case 1:
            goto instructions;
            break;
        case 2:
            return;
        default:
            printf("That's not a valid input!");
            goto menu;
            break;
    }

    instructions:
        printf("girl idk just live");
        scanf("%d");
        goto menu;

    return;
}

=======
>>>>>>> 8c9c6f0061ec7ed89efe90df22d00381e2c20764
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
        board[snakeY][snakeX][2] = 2;
        break;
    case 'd':
        board[snakeY][snakeX][2] = 0;
        snakeX = snakeX + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            goto die;
        }
        board[snakeY][snakeX][2] = 2;
        break;
    case 's':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY + 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            goto die;
        }
        board[snakeY][snakeX][2] = 2;
        break;
    case 'w':
        board[snakeY][snakeX][2] = 0;
        snakeY = snakeY - 1;
        if (board[snakeY][snakeX][2] == 1)
        {
            goto die;
        }
        board[snakeY][snakeX][2] = 2;
        break;
    default:
        break;
    }

    clearConsole();
    printBoard();
    goto game;

    die:
    printf("Stupid fuck you hit a wall");
    return;
}

void startGame(){

    // INITIALIZE

    board[snakeY][snakeX][2] = 2; //set snake pos to here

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
    menu:
    printf("SNAKE");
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
            goto instructions;
            break;
        case 2:
            return;
        default:
            break;
    }

    instructions:
        printf("girl idk just live\n");
        goto menu;

    return;
}


int main() {
    srand(time(NULL));
    printf("Hello!\n");
    printMenu();
    return 0;
}