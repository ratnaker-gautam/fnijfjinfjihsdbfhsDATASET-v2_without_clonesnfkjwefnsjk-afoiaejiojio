//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MONSTERS 5
#define MAX_TREASURES 5
#define DUNGEON_SIZE 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[20];
    int health;
    Position position;
} Monster;

typedef struct {
    char name[20];
    Position position;
} Treasure;

Monster monsters[MAX_MONSTERS];
Treasure treasures[MAX_TREASURES];
Position player;
int player_health = 100;
int treasures_collected = 0;

// Function prototypes
void initialize_game();
void print_dungeon();
int move_player(char direction);
void encounter_monster(Monster *monster);
void collect_treasure(Treasure *treasure);
void game_over();

int main() {
    char command;

    initialize_game();
    
    while (1) {
        print_dungeon();
        printf("Health: %d | Treasures Collected: %d\n", player_health, treasures_collected);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            printf("Thanks for playing!\n");
            break;
        } else if (move_player(command) == 1) {
            // Check for encounters
            for (int i = 0; i < MAX_MONSTERS; i++) {
                if (monsters[i].position.x == player.x && monsters[i].position.y == player.y) {
                    encounter_monster(&monsters[i]);
                }
            }
            for (int i = 0; i < MAX_TREASURES; i++) {
                if (treasures[i].position.x == player.x && treasures[i].position.y == player.y) {
                    collect_treasure(&treasures[i]);
                }
            }
        }
        if (player_health <= 0) {
            game_over();
            break;
        }
    }

    return 0;
}

void initialize_game() {
    srand(time(0));
    player.x = rand() % DUNGEON_SIZE;
    player.y = rand() % DUNGEON_SIZE;
    
    for (int i = 0; i < MAX_MONSTERS; i++) {
        sprintf(monsters[i].name, "Monster%d", i + 1);
        monsters[i].health = rand() % 20 + 10;
        monsters[i].position.x = rand() % DUNGEON_SIZE;
        monsters[i].position.y = rand() % DUNGEON_SIZE;
    }

    for (int i = 0; i < MAX_TREASURES; i++) {
        sprintf(treasures[i].name, "Treasure%d", i + 1);
        treasures[i].position.x = rand() % DUNGEON_SIZE;
        treasures[i].position.y = rand() % DUNGEON_SIZE;
    }
}

void print_dungeon() {
    printf("\nDUNGEON MAP:\n");
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("P "); // Player
            } else {
                int monster_here = 0;
                for (int k = 0; k < MAX_MONSTERS; k++) {
                    if (monsters[k].position.x == i && monsters[k].position.y == j) {
                        printf("M "); // Monster
                        monster_here = 1;
                        break;
                    }
                }
                if (!monster_here) {
                    int treasure_here = 0;
                    for (int l = 0; l < MAX_TREASURES; l++) {
                        if (treasures[l].position.x == i && treasures[l].position.y == j) {
                            printf("T "); // Treasure
                            treasure_here = 1;
                            break;
                        }
                    }
                    if (!treasure_here) {
                        printf("- "); // Empty space
                    }
                }
            }
        }
        printf("\n");
    }
}

int move_player(char direction) {
    int new_x = player.x;
    int new_y = player.y;
    
    if (direction == 'w') new_x -= 1;  // Move up
    else if (direction == 's') new_x += 1; // Move down
    else if (direction == 'a') new_y -= 1; // Move left
    else if (direction == 'd') new_y += 1; // Move right
    else {
        printf("Invalid command! Use w/a/s/d to move.\n");
        return 0; // Invalid move
    }

    if (new_x >= 0 && new_x < DUNGEON_SIZE && new_y >= 0 && new_y < DUNGEON_SIZE) {
        player.x = new_x;
        player.y = new_y;
        return 1; // Successful move
    } else {
        printf("Can't move there! Out of bounds.\n");
        return 0; // Invalid move
    }
}

void encounter_monster(Monster *monster) {
    printf("You encountered %s!\n", monster->name);
    while (monster->health > 0 && player_health > 0) {
        // Simulate a battle
        int player_attack = rand() % 10 + 1;
        int monster_attack = rand() % 5 + 1;
        
        monster->health -= player_attack;
        player_health -= monster_attack;
        printf("You dealt %d damage to %s (remaining health: %d).\n", player_attack, monster->name, monster->health);
        printf("You received %d damage from %s.\n", monster_attack, monster->name);
    }

    if (player_health > 0) {
        printf("You defeated the monster!\n");
    } else {
        printf("You were defeated by %s...\n", monster->name);
    }
}

void collect_treasure(Treasure *treasure) {
    printf("You collected %s!\n", treasure->name);
    treasures_collected++;
    treasure->position.x = -1; // Move the treasure out of the game space
    treasure->position.y = -1;
}

void game_over() {
    printf("Game Over! You were defeated in the dungeon.\n");
    printf("Total Treasures Collected: %d\n", treasures_collected);
}