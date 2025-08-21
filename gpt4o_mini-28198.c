//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    char symbol;
} Monster;

typedef struct {
    int x;
    int y;
    char symbol;
} Treasure;

Player player;
Monster monsters[5];
Treasure treasures[3];

void initialize() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;

    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        monsters[i].x = rand() % WIDTH;
        monsters[i].y = rand() % HEIGHT;
        monsters[i].symbol = 'M';
    }

    for (int i = 0; i < 3; i++) {
        treasures[i].x = rand() % WIDTH;
        treasures[i].y = rand() % HEIGHT;
        treasures[i].symbol = 'T';
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("P");
            } else {
                int isMonster = 0, isTreasure = 0;
                for (int i = 0; i < 5; i++) {
                    if (monsters[i].x == x && monsters[i].y == y) {
                        printf("%c", monsters[i].symbol);
                        isMonster = 1;
                        break;
                    }
                }
                for (int i = 0; i < 3; i++) {
                    if (treasures[i].x == x && treasures[i].y == y) {
                        printf("%c", treasures[i].symbol);
                        isTreasure = 1;
                        break;
                    }
                }
                if (!isMonster && !isTreasure) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(char input) {
    switch(input) {
        case 'w': if (player.y > 0) player.y--; break;
        case 's': if (player.y < HEIGHT - 1) player.y++; break;
        case 'a': if (player.x > 0) player.x--; break;
        case 'd': if (player.x < WIDTH - 1) player.x++; break;
    }
}

void gameLoop() {
    char command;
    while (1) {
        draw();
        printf("Move (w/a/s/d): ");
        command = getchar();
        while(getchar() != '\n'); // Clear the input buffer
        movePlayer(command);
        
        for (int i = 0; i < 5; i++) {
            if (player.x == monsters[i].x && player.y == monsters[i].y) {
                printf("You have been caught by a monster!\n");
                exit(0);
            }
        }

        for (int i = 0; i < 3; i++) {
            if (player.x == treasures[i].x && player.y == treasures[i].y) {
                printf("You found a treasure!\n");
                treasures[i].x = -1; // Move treasure off the screen
                treasures[i].y = -1;
            }
        }
        
        sleep(1);
    }
}

int main() {
    initialize();
    gameLoop();
    return 0;
}