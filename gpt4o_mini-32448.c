//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define DUNGEON_SIZE 10
#define NUM_MONSTERS 3
#define MAX_TREASURE 5
#define PLAYER_HEALTH 100
#define MONSTER_HEALTH 50

typedef struct {
    int x;
    int y;
    int health;
    bool alive;
} Entity;

Entity player;
Entity monsters[NUM_MONSTERS];
int treasures[MAX_TREASURE][2];
int collectedTreasures = 0;
pthread_mutex_t lock;

void* monster_action(void* arg) {
    Entity* monster = (Entity*)arg;
    while (monster->alive) {
        int move = rand() % 4;  // random direction
        if (move == 0 && monster->x > 0) monster->x--;          // left
        else if (move == 1 && monster->x < DUNGEON_SIZE-1) monster->x++;  // right
        else if (move == 2 && monster->y > 0) monster->y--;      // up
        else if (move == 3 && monster->y < DUNGEON_SIZE-1) monster->y++;  // down

        sleep(1);  // monster action delay
    }
    return NULL;
}

void print_dungeon() {
    printf("\nCurrent Dungeon Layout:\n");
    char dungeon[DUNGEON_SIZE][DUNGEON_SIZE] = { '.' };
    
    dungeon[player.y][player.x] = 'P';
    
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (monsters[i].alive) {
            dungeon[monsters[i].y][monsters[i].x] = 'M';
        }
    }

    for (int i = 0; i < MAX_TREASURE; i++) {
        dungeon[treasures[i][1]][treasures[i][0]] = 'T';
    }

    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }

    printf("Player Health: %d\n", player.health);
}

void collect_treasure(int x, int y) {
    for (int i = 0; i < MAX_TREASURE; i++) {
        if (treasures[i][0] == x && treasures[i][1] == y) {
            pthread_mutex_lock(&lock);
            treasures[i][0] = -1; // Remove collected treasure
            treasures[i][1] = -1;
            collectedTreasures++;
            pthread_mutex_unlock(&lock);
            printf("Treasure collected! Total treasures: %d\n", collectedTreasures);
            break;
        }
    }
}

void check_encounters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        if (monsters[i].alive && player.x == monsters[i].x && player.y == monsters[i].y) {
            printf("Encountered a Monster! Fight or Flee?\n");
            printf("1. Fight\n2. Flee\n> ");
            int choice;
            scanf("%d", &choice);
            if (choice == 1) {
                int damage = rand() % 20 + 10; // player attacks monster
                monsters[i].health -= damage;
                printf("You dealt %d damage!\n", damage);
                if (monsters[i].health <= 0) {
                    monsters[i].alive = false;
                    printf("You defeated the monster!\n");
                } else {
                    damage = rand() % 10 + 5; // monster attacks player
                    player.health -= damage;
                    printf("Monster dealt %d damage!\n", damage);
                }
            } else {
                printf("You fled!\n");
            }
        }
    }
}

void player_action() {
    char action;
    printf("Choose your action (W/A/S/D to move, C to collect): ");
    while (true) {
        scanf(" %c", &action);
        if (action == 'W' || action == 'w') player.y = (player.y > 0) ? player.y - 1 : 0;
        else if (action == 'S' || action == 's') player.y = (player.y < DUNGEON_SIZE - 1) ? player.y + 1 : DUNGEON_SIZE - 1;
        else if (action == 'A' || action == 'a') player.x = (player.x > 0) ? player.x - 1 : 0;
        else if (action == 'D' || action == 'd') player.x = (player.x < DUNGEON_SIZE - 1) ? player.x + 1 : DUNGEON_SIZE - 1;
        else if (action == 'C' || action == 'c') collect_treasure(player.x, player.y);
        
        print_dungeon();
        check_encounters();
        
        if (player.health <= 0) {
            printf("You died!\nGame Over.\n");
            exit(0);
        }
    }
}

void initialize_game() {
    srand(time(0));
    player.x = DUNGEON_SIZE / 2;
    player.y = DUNGEON_SIZE / 2;
    player.health = PLAYER_HEALTH;

    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].x = rand() % DUNGEON_SIZE;
        monsters[i].y = rand() % DUNGEON_SIZE;
        monsters[i].health = MONSTER_HEALTH;
        monsters[i].alive = true;
    }

    for (int i = 0; i < MAX_TREASURE; i++) {
        treasures[i][0] = rand() % DUNGEON_SIZE;
        treasures[i][1] = rand() % DUNGEON_SIZE;
    }

    pthread_mutex_init(&lock, NULL);
}

int main() {
    initialize_game();
    pthread_t monsterThreads[NUM_MONSTERS];

    for (int i = 0; i < NUM_MONSTERS; i++) {
        pthread_create(&monsterThreads[i], NULL, monster_action, (void*)&monsters[i]);
    }

    print_dungeon();
    player_action();

    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].alive = false; // clean up threads safely
        pthread_join(monsterThreads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}