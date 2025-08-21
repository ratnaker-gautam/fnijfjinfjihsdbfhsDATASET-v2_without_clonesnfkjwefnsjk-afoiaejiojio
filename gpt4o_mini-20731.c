//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 15

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    char type;
} Enemy;

void initializePlayer(Player *player) {
    player->position.x = WIDTH / 2;
    player->position.y = HEIGHT / 2;
    player->health = 100;
}

void placeEnemies(Enemy enemies[], int enemyCount) {
    for (int i = 0; i < enemyCount; i++) {
        enemies[i].position.x = rand() % WIDTH;
        enemies[i].position.y = rand() % HEIGHT;
        enemies[i].type = (rand() % 2) ? 'G' : 'S';  // G for Ghost, S for Skeleton
    }
}

void draw(Player *player, Enemy enemies[], int enemyCount) {
    system("clear"); // For Linux, use clear to refresh the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player->position.x && i == player->position.y) {
                printf("P"); // Player
            } else {
                int isEnemy = 0;
                for (int k = 0; k < enemyCount; k++) {
                    if (j == enemies[k].position.x && i == enemies[k].position.y) {
                        printf("%c", enemies[k].type); // Enemy
                        isEnemy = 1;
                        break;
                    }
                }
                if (!isEnemy) {
                    printf("."); // Empty space
                }
            }
        }
        printf("\n");
    }
    printf("Health: %d\n", player->health);
}

void movePlayer(Player *player, char input) {
    switch (input) {
        case 'w': if (player->position.y > 0) player->position.y--; break;
        case 's': if (player->position.y < HEIGHT - 1) player->position.y++; break;
        case 'a': if (player->position.x > 0) player->position.x--; break;
        case 'd': if (player->position.x < WIDTH - 1) player->position.x++; break;
    }
}

int checkForEnemy(Player *player, Enemy enemies[], int enemyCount) {
    for (int i = 0; i < enemyCount; i++) {
        if ((player->position.x == enemies[i].position.x) && (player->position.y == enemies[i].position.y)) {
            return 1; // Encounter with enemy
        }
    }
    return 0; // No encounter
}

void encounter(Player *player) {
    printf("You encountered an enemy! You lose health!\n");
    player->health -= 10;
    if (player->health <= 0) {
        printf("You have been defeated!\n");
        exit(0); // Game over
    }
}

int main() {
    srand(time(NULL));
    Player player;
    const int enemyCount = 5;
    Enemy enemies[enemyCount];

    initializePlayer(&player);
    placeEnemies(enemies, enemyCount);

    char input;
    while (player.health > 0) {
        draw(&player, enemies, enemyCount);
        printf("Move (w/a/s/d): ");
        input = getchar();
        while (getchar() != '\n'); // Flush input buffer

        movePlayer(&player, input);
        if (checkForEnemy(&player, enemies, enemyCount)) {
            encounter(&player);
        }
        sleep(1); // Slow down the game loop
    }

    return 0;
}