//GPT-4o-mini DATASET v1.0 Category: Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 2
#define MAX_MONSTERS 2

typedef struct {
    char name[30];
    int health;
    int power;
} Monster;

typedef struct {
    char name[30];
    int value;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    Monster monsters[MAX_MONSTERS];
    int item_count;
    int monster_count;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int current_room;
    int items_collected;
    int treasures_collected;
} GameState;

void initialize_game(GameState *game) {
    strcpy(game->rooms[0].description, "You are in a dark cave.");
    game->rooms[0].items[0] = (Item){"Old Coin", 10};
    game->rooms[0].item_count = 1;
    game->rooms[0].monsters[0] = (Monster){"Goblin", 30, 5};
    game->rooms[0].monster_count = 1;

    strcpy(game->rooms[1].description, "You are in a swirling mist.");
    game->rooms[1].items[0] = (Item){"Mysterious Amulet", 50};
    game->rooms[1].item_count = 1;
    game->rooms[1].monsters[0] = (Monster){"Wraith", 40, 7};
    game->rooms[1].monster_count = 1;

    strcpy(game->rooms[2].description, "A sunny glade with flowers.");
    game->rooms[2].item_count = 0; // No items here
    game->rooms[2].monster_count = 0; // No monsters here

    strcpy(game->rooms[3].description, "An eerie forest.");
    game->rooms[3].items[0] = (Item){"Golden Key", 100};
    game->rooms[3].item_count = 1;
    game->rooms[3].monsters[0] = (Monster){"Forest Spirit", 50, 8};
    game->rooms[3].monster_count = 1;

    strcpy(game->rooms[4].description, "A treasure chamber filled with gold!");
    game->rooms[4].item_count = 0; // No items here
    game->rooms[4].monster_count = 0; // No monsters here

    game->current_room = 0;
    game->items_collected = 0;
    game->treasures_collected = 0;
}

void display_room(GameState *game) {
    printf("\n--- Room Description ---\n");
    printf("%s\n", game->rooms[game->current_room].description);
    
    if (game->rooms[game->current_room].item_count > 0) {
        printf("Items available:\n");
        for (int i = 0; i < game->rooms[game->current_room].item_count; i++) {
            printf("- %s (value: %d)\n", game->rooms[game->current_room].items[i].name, game->rooms[game->current_room].items[i].value);
        }
    }

    if (game->rooms[game->current_room].monster_count > 0) {
        printf("Monsters present:\n");
        for (int i = 0; i < game->rooms[game->current_room].monster_count; i++) {
            printf("- %s (health: %d, power: %d)\n", game->rooms[game->current_room].monsters[i].name, game->rooms[game->current_room].monsters[i].health, game->rooms[game->current_room].monsters[i].power);
        }
    }
}

void collect_item(GameState *game, int item_index) {
    Item item = game->rooms[game->current_room].items[item_index];
    printf("You have collected: %s\n", item.name);
    game->rooms[game->current_room].item_count--;
    game->items_collected++;
}

void face_monster(GameState *game, int monster_index) {
    Monster *monster = &game->rooms[game->current_room].monsters[monster_index];
    printf("You are fighting a %s!\n", monster->name);
    
    while (monster->health > 0) {
        printf("Monster attacks! You lose %d health!\n", monster->power);
        monster->health -= rand() % 15; // Random player attack
        
        if (monster->health > 0) {
            printf("%s is still alive with %d health left.\n", monster->name, monster->health);
        } else {
            printf("You have defeated the %s!\n", monster->name);
            game->rooms[game->current_room].monster_count--;
            break;
        }
    }
}

void navigate_rooms(GameState *game) {
    if (game->current_room < MAX_ROOMS - 1) {
        game->current_room++;
    } else {
        printf("You have reached the final room!\n");
    }
}

void display_status(GameState *game) {
    printf("\n--- Game Status ---\n");
    printf("Items collected: %d\n", game->items_collected);
}

int main() {
    srand(time(NULL));
    GameState game;
    initialize_game(&game);
    
    char command[20];
    int action_choice;
    
    while (1) {
        display_room(&game);
        display_status(&game);
        
        printf("Enter command (collect, fight, navigate, exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "collect") == 0) {
            printf("Which item do you want to collect? (0-%d): ", game.rooms[game.current_room].item_count - 1);
            scanf("%d", &action_choice);
            if (action_choice < game.rooms[game.current_room].item_count) {
                collect_item(&game, action_choice);
            } else {
                printf("Invalid item choice!\n");
            }
        } else if (strcmp(command, "fight") == 0) {
            if (game.rooms[game.current_room].monster_count > 0) {
                printf("Which monster do you want to fight? (0-%d): ", game.rooms[game.current_room].monster_count - 1);
                scanf("%d", &action_choice);
                if (action_choice < game.rooms[game.current_room].monster_count) {
                    face_monster(&game, action_choice);
                } else {
                    printf("Invalid monster choice!\n");
                }
            } else {
                printf("No monsters to fight in this room!\n");
            }
        } else if (strcmp(command, "navigate") == 0) {
            navigate_rooms(&game);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game...\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
    }
    
    return 0;
}