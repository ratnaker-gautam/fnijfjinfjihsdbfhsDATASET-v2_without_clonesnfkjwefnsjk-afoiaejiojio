//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define NUM_ENEMIES 5
#define MAX_ROOMS 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int health;
} Enemy;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Player player;
Enemy enemies[NUM_ENEMIES];

void generate_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '.';
        }
    }

    for (int r = 0; r < MAX_ROOMS; r++) {
        int room_x = rand() % (DUNGEON_WIDTH - 2) + 1;
        int room_y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        int room_width = rand() % 3 + 2;
        int room_height = rand() % 3 + 2;

        for (int i = room_y; i < room_y + room_height && i < DUNGEON_HEIGHT; i++) {
            for (int j = room_x; j < room_x + room_width && j < DUNGEON_WIDTH; j++) {
                dungeon[i][j] = '#';
            }
        }
    }
}

void *enemy_thread(void *arg) {
    Enemy *enemy = (Enemy *)arg;
    while (enemy->health > 0) {
        printf("Enemy at (%d, %d) has %d health.\n", enemy->x, enemy->y, enemy->health);
        sleep(1);
    }
    return NULL;
}

void spawn_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % DUNGEON_WIDTH;
        enemies[i].y = rand() % DUNGEON_HEIGHT;
        enemies[i].health = 100;

        pthread_t thread;
        pthread_create(&thread, NULL, enemy_thread, (void *)&enemies[i]);
        pthread_detach(thread);
    }
}

void print_dungeon() {
    printf("\nDungeon Layout:\n");
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("P ");
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void initialize_game() {
    srand(time(NULL));
    player.x = 1;
    player.y = 1;
    generate_dungeon();
    spawn_enemies();
}

void move_player(char direction) {
    switch (direction) {
        case 'w': if (player.y > 0) player.y--; break; // up
        case 's': if (player.y < DUNGEON_HEIGHT - 1) player.y++; break; // down
        case 'a': if (player.x > 0) player.x--; break; // left
        case 'd': if (player.x < DUNGEON_WIDTH - 1) player.x++; break; // right
        default: printf("Invalid move!\n"); return;
    }
    print_dungeon();
}

int main() {
    initialize_game();
    print_dungeon();

    char command;
    while (1) {
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        if (command == 'q') {
            break;
        }
        move_player(command);
    }

    printf("Exiting game.\n");
    return 0;
}