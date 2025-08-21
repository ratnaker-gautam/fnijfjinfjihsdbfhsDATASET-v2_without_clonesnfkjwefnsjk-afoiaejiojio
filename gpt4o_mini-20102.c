//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5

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
    int health;
} Enemy;

char map[HEIGHT][WIDTH];
Player player;
Enemy enemies[MAX_ENEMIES];
int enemyCount;

void initialize() {
    // Initialize the player
    player.position.x = WIDTH / 2;
    player.position.y = HEIGHT / 2;
    player.health = 100;

    // Fill map with walls and floor
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                map[y][x] = '#'; // walls
            } else {
                map[y][x] = '.'; // floor
            }
        }
    }

    // Place enemies randomly
    enemyCount = rand() % MAX_ENEMIES + 1;
    for (int i = 0; i < enemyCount; i++) {
        enemies[i].position.x = rand() % (WIDTH - 2) + 1;
        enemies[i].position.y = rand() % (HEIGHT - 2) + 1; 
        enemies[i].health = 50;
        // Ensure enemies do not occupy the same space as the player
        while (enemies[i].position.x == player.position.x && enemies[i].position.y == player.position.y) {
            enemies[i].position.x = rand() % (WIDTH - 2) + 1;
            enemies[i].position.y = rand() % (HEIGHT - 2) + 1; 
        }
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.position.x && y == player.position.y) {
                printf("P"); // Player
            } else {
                int isEnemy = 0;
                for (int i = 0; i < enemyCount; i++) {
                    if (enemies[i].position.x == x && enemies[i].position.y == y) {
                        printf("E"); // Enemy
                        isEnemy = 1;
                        break;
                    }
                }
                if (!isEnemy) {
                    printf("%c", map[y][x]);
                }
            }
        }
        printf("\n");
    }
    printf("Health: %d\n", player.health);
}

void movePlayer(char input) {
    int newX = player.position.x;
    int newY = player.position.y;

    if (input == 'w') newY--; // Move up
    else if (input == 's') newY++; // Move down
    else if (input == 'a') newX--; // Move left
    else if (input == 'd') newX++; // Move right

    // Check for collision with walls
    if (map[newY][newX] != '#') {
        player.position.x = newX;
        player.position.y = newY;
    }

    // Check for enemy collision
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].position.x == player.position.x && enemies[i].position.y == player.position.y) {
            player.health -= 10; // Take damage from enemy
            printf("Ouch! An enemy hit you! %d health remaining.\n", player.health);
        }
    }
}

int main() {
    srand(time(NULL));
    initialize();

    char input;
    while (player.health > 0) {
        draw();
        printf("Move (w/a/s/d): ");
        scanf(" %c", &input);

        movePlayer(input);

        // Add a little pause to make the game more smooth
        usleep(300000); // Sleep for 300 milliseconds
    }
    
    printf("You have been defeated! Game Over.\n");
    return 0;
}