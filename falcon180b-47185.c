//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define R 0
#define G 1
#define B 2
#define W 3
#define X 4

int main() {
    srand(time(NULL));
    int playerx = 0;
    int playery = 0;
    int map[50][50] = {0};
    int treasurex = rand() % 50;
    int treasurey = rand() % 50;

    map[treasurex][treasurey] = '*';

    while(1) {
        system("clear");
        for(int i = 0; i < 50; i++) {
            for(int j = 0; j < 50; j++) {
                if(map[i][j] == '*')
                    printf("\033[1;31m*\033[0m");
                else if(map[i][j] == '#')
                    printf("\033[1;31m#\033[0m");
                else if(map[i][j] == 'X')
                    printf("\033[1;31mX\033[0m");
                else if(map[i][j] == 'W')
                    printf("\033[1;31mW\033[0m");
                else
                    printf(" ");
            }
            printf("\n");
        }
        printf("\033[1;31mYou are at (%d, %d)\033[0m\n", playerx, playery);

        char move;
        scanf("%c", &move);

        switch(move) {
            case 'w':
                if(playery > 0 && map[playerx][playery-1]!= '#') {
                    playery--;
                }
                break;
            case's':
                if(playery < 49 && map[playerx][playery+1]!= '#') {
                    playery++;
                }
                break;
            case 'a':
                if(playerx > 0 && map[playerx-1][playery]!= '#') {
                    playerx--;
                }
                break;
            case 'd':
                if(playerx < 49 && map[playerx+1][playery]!= '#') {
                    playerx++;
                }
                break;
            default:
                printf("\033[1;31mInvalid move\033[0m\n");
        }

        if(map[playerx][playery] == '*') {
            printf("\033[1;32mYou found the treasure!\033[0m\n");
            break;
        } else if(map[playerx][playery] == 'X') {
            printf("\033[1;31mYou fell into a pit and died.\033[0m\n");
            break;
        }
    }

    return 0;
}