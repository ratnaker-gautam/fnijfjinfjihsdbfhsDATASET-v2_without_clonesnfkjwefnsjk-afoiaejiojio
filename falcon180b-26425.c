//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: mind-bending
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 24

char map[HEIGHT][WIDTH];
int playerX = 0, playerY = 0, score = 0;

void generateMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    map[0][0] = '@';
}

void drawMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int move(char direction) {
    if (direction == 'w' && playerY > 0 && map[playerY - 1][playerX] == '.') {
        playerY--;
        return 1;
    } else if (direction =='s' && playerY < HEIGHT - 1 && map[playerY + 1][playerX] == '.') {
        playerY++;
        return 1;
    } else if (direction == 'a' && playerX > 0 && map[playerY][playerX - 1] == '.') {
        playerX--;
        return 1;
    } else if (direction == 'd' && playerX < WIDTH - 1 && map[playerY][playerX + 1] == '.') {
        playerX++;
        return 1;
    }
    return 0;
}

int main() {
    generateMap();
    drawMap();
    
    char input;
    while (1) {
        input = getchar();
        if (input == 27) {
            printf("\nScore: %d\n", score);
            return 0;
        } else if (input >= 'a' && input <= 'z') {
            move(input);
            drawMap();
        }
    }
    
    return 0;
}