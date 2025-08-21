//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    
    int width = 80;
    int height = 25;
    int playerX = 0;
    int playerY = 0;
    
    char map[height][width];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
    
    int score = 0;
    
    while (1) {
        system("clear");
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
        printf("Score: %d\n", score);
        fflush(stdout);
        
        char input = getchar();
        if (input == 'w' && playerY > 0 && map[playerY - 1][playerX] == '.') {
            playerY--;
            score++;
        }
        else if (input =='s' && playerY < height - 1 && map[playerY + 1][playerX] == '.') {
            playerY++;
            score++;
        }
        else if (input == 'a' && playerX > 0 && map[playerY][playerX - 1] == '.') {
            playerX--;
            score++;
        }
        else if (input == 'd' && playerX < width - 1 && map[playerY][playerX + 1] == '.') {
            playerX++;
            score++;
        }
        else {
            continue;
        }
        
        if (score == width * height) {
            printf("You win!\n");
            break;
        }
    }
    
    return 0;
}