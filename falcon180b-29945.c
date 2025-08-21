//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice;
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Choose your difficulty level:\n");
    printf("1. Easy\n");
    printf("2. Medium\n");
    printf("3. Hard\n");
    scanf("%d", &choice);
    system("clear");
    int playerX = 0, playerY = 0, ghostX = 0, ghostY = 0;
    char map[10][10];
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            map[i][j] = '#';
        }
    }
    map[playerY][playerX] = '@';
    map[ghostY][ghostX] = 'G';
    printf("You are in room %d,%d\n", playerX, playerY);
    printf("The ghost is in room %d,%d\n", ghostX, ghostY);
    printMap(map);
    while(1){
        char move;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &move);
        switch(move){
            case 'w':
                if(playerY > 0 && map[playerY-1][playerX]!= '#'){
                    playerY--;
                }
                break;
            case 'a':
                if(playerX > 0 && map[playerY][playerX-1]!= '#'){
                    playerX--;
                }
                break;
            case's':
                if(playerY < 9 && map[playerY+1][playerX]!= '#'){
                    playerY++;
                }
                break;
            case 'd':
                if(playerX < 9 && map[playerY][playerX+1]!= '#'){
                    playerX++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }
        if(map[playerY][playerX] == 'G'){
            printf("You have been caught by the ghost! Game over.\n");
            exit(0);
        }
        if(playerX == ghostX && playerY == ghostY){
            printf("You have caught the ghost! Congratulations!\n");
            exit(0);
        }
        system("clear");
        printMap(map);
    }
    return 0;
}

void printMap(char map[10][10]){
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}