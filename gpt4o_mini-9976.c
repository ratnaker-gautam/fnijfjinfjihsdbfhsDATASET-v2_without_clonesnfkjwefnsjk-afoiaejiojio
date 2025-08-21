//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BUFF 256
#define MAX_ITEMS 10
#define MAX_ENEMIES 5

typedef struct {
    char name[MAX_BUFF];
    int health;
    int attack;
    int defense;
} Player;

typedef struct {
    char name[MAX_BUFF];
    int health;
    int attack;
    int defense;
} Enemy;

typedef struct {
    char name[MAX_BUFF];
    int effect;
} Item;

void clear_screen() {
    printf("\033[H\033[J");
}

void print_welcome() {
    clear_screen();
    printf("=======================================\n");
    printf("         WELCOME TO THE ADVENTURE     \n");
    printf("=======================================\n");
    printf("  A world filled with monsters and treasures awaits you!\n");
    printf("  Prepare to embark on an epic quest!\n");
    printf("=======================================\n");
    getchar();
}

void init_player(Player *p) {
    strcpy(p->name, "Hero");
    p->health = 100;
    p->attack = 20;
    p->defense = 5;
}

void init_enemy(Enemy *e, const char *name, int health, int attack, int defense) {
    strcpy(e->name, name);
    e->health = health;
    e->attack = attack;
    e->defense = defense;
}

void init_item(Item *item, const char *name, int effect) {
    strcpy(item->name, name);
    item->effect = effect;
}

void print_stats(Player *p) {
    printf("Player: %s | Health: %d | Attack: %d | Defense: %d\n",
           p->name, p->health, p->attack, p->defense);
}

void print_enemy(Enemy *e) {
    printf("Enemy: %s | Health: %d | Attack: %d | Defense: %d\n",
           e->name, e->health, e->attack, e->defense);
}

void battle(Player *p, Enemy *e) {
    printf("A wild %s appears!\n", e->name);
    while (p->health > 0 && e->health > 0) {
        // Player attack
        int damage = (p->attack - e->defense > 0) ? (p->attack - e->defense) : 0;
        e->health -= damage;
        printf("%s attacks %s for %d damage!\n", p->name, e->name, damage);
        
        // Enemy attack
        damage = (e->attack - p->defense > 0) ? (e->attack - p->defense) : 0;
        p->health -= damage;
        printf("%s attacks %s for %d damage!\n", e->name, p->name, damage);
        
        printf("Current Stats - %s: %d | %s: %d\n", p->name, p->health, e->name, e->health);
        
        getchar();
    }

    if (p->health <= 0) {
        printf("You have been defeated by %s...\n", e->name);
    } else {
        printf("You have defeated %s!\n", e->name);
    }
    getchar();
}

void use_item(Player *p, Item *item) {
    printf("Using item: %s\n", item->name);
    if (strcmp(item->name, "Health Potion") == 0) {
        p->health += item->effect;
        printf("You regain %d health!\n", item->effect);
    }
    getchar();
}

void game_loop() {
    Player player;
    init_player(&player);
    
    Enemy enemies[MAX_ENEMIES];
    init_enemy(&enemies[0], "Goblin", 30, 10, 2);
    init_enemy(&enemies[1], "Orc", 50, 15, 3);
    init_enemy(&enemies[2], "Troll", 70, 20, 4);
    init_enemy(&enemies[3], "Dragon", 100, 25, 10);
    init_enemy(&enemies[4], "Vampire", 80, 18, 5);
    
    Item items[MAX_ITEMS];
    init_item(&items[0], "Health Potion", 20);
    init_item(&items[1], "Strength Elixir", 10);
    init_item(&items[2], "Defense Shield", 5);
    
    print_welcome();
    char command[MAX_BUFF];
    
    while (player.health > 0) {
        clear_screen();
        print_stats(&player);
        printf("Commands: [attack / use item / exit]\n");
        
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "attack") == 0) {
            int enemy_index = rand() % MAX_ENEMIES;
            battle(&player, &enemies[enemy_index]);
        } else if (strcmp(command, "use item") == 0) {
            printf("Choose an item to use: [Health Potion, Strength Elixir, Defense Shield]\n");
            printf("> ");
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0; // Remove newline character
            for (int i = 0; i < MAX_ITEMS; i++) {
                if (strcmp(command, items[i].name) == 0) {
                    use_item(&player, &items[i]);
                    break;
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing! Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
            getchar();
        }
    }
    
    if (player.health <= 0) {
        printf("Game Over! Your adventure ends here.\n");
    }
}

int main() {
    srand(time(0));
    game_loop();
    return 0;
}