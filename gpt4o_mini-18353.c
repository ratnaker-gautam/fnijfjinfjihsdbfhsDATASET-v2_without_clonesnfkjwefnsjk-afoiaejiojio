//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SIZE 10

char maze[SIZE][SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', ' ', 'E', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

typedef struct {
    int x, y;
} Player;

void printMaze(Player *p1, Player *p2) {
    system("clear");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == p1->y && j == p1->x) {
                printf("1 ");
            } else if (i == p2->y && j == p2->x) {
                printf("2 ");
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

int isValidMove(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[y][x] != '#';
}

void movePlayer(Player *player, char direction) {
    int newX = player->x;
    int newY = player->y;

    switch (direction) {
        case 'W': case 'w':
            newY--;
            break;
        case 'A': case 'a':
            newX--;
            break;
        case 'S': case 's':
            newY++;
            break;
        case 'D': case 'd':
            newX++;
            break;
        default:
            printf("Invalid move! Use W, A, S, D to move.\n");
            return;
    }

    if (isValidMove(newX, newY)) {
        player->x = newX;
        player->y = newY;
    } else {
        printf("You hit a wall!\n");
    }
}

int checkWin(Player *player) {
    return maze[player->y][player->x] == 'E';
}

int main() {
    Player player1 = {1, 1};
    Player player2 = {8, 1};
    
    char input;
    printf("Welcome to the Multiplayer Maze Route Finder!\n");
    
    while (1) {
        printMaze(&player1, &player2);
        
        if (checkWin(&player1)) {
            printf("Player 1 (1) wins!\n");
            break;
        }
        if (checkWin(&player2)) {
            printf("Player 2 (2) wins!\n");
            break;
        }
        
        printf("Player 1, enter your move (W/A/S/D): ");
        input = getchar();
        getchar(); // consume the newline character
        movePlayer(&player1, input);
        
        printMaze(&player1, &player2);
        
        if (checkWin(&player1)) {
            printf("Player 1 (1) wins!\n");
            break;
        }
        if (checkWin(&player2)) {
            printf("Player 2 (2) wins!\n");
            break;
        }

        printf("Player 2, enter your move (W/A/S/D): ");
        input = getchar();
        getchar(); // consume the newline character
        movePlayer(&player2, input);
    }
    
    return 0;
}