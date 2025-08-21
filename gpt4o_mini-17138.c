//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_ENEMIES 5
#define ITEM_NAME_LENGTH 20

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int attack;
    int healing;
} Item;

typedef struct {
    char name[MAX_LENGTH];
    int health;
    int attackPower;
} Player;

typedef struct {
    char name[MAX_LENGTH];
    int health;
    int attackPower;
} Enemy;

void initPlayer(Player *p) {
    printf("Enter your hero's name: ");
    fgets(p->name, MAX_LENGTH, stdin);
    p->name[strcspn(p->name, "\n")] = 0; // Remove newline character
    p->health = 100;
    p->attackPower = 10;
}

void initEnemy(Enemy *e, int index) {
    const char *enemyNames[] = {"Goblin", "Orc", "Troll", "Vampire", "Zombie"};
    e->health = (rand() % 40) + 30; // Enemies between 30 and 70 health
    e->attackPower = (rand() % 5) + 5; // Enemies between 5 and 10 attack
    strncpy(e->name, enemyNames[index % 5], MAX_LENGTH);
}

void displayStats(Player *p) {
    printf("%s's Health: %d\n", p->name, p->health);
}

void displayEnemyStats(Enemy *e) {
    printf("%s's Health: %d\n", e->name, e->health);
}

int attack(Enemy *e, Player *p) {
    e->health -= p->attackPower;
    printf("%s attacks %s for %d damage!\n", p->name, e->name, p->attackPower);
    return e->health > 0;
}

int enemyAttack(Enemy *e, Player *p) {
    p->health -= e->attackPower;
    printf("%s attacks %s for %d damage!\n", e->name, p->name, e->attackPower);
    return p->health > 0;
}

void heal(Player *p) {
    int healAmount = 15;
    p->health += healAmount;
    printf("%s heals for %d health!\n", p->name, healAmount);
}

void generateItems(Item *items) {
    strcpy(items[0].name, "Health Potion");
    items[0].healing = 15;
    items[0].attack = 0; // No attack power
    
    strcpy(items[1].name, "Sword");
    items[1].healing = 0;
    items[1].attack = 5; // Attack power
}

void displayItems(Item *items) {
    printf("Available items:\n");
    for (int i = 0; i < 2; i++) {
        printf("%d. %s - Attack: %d, Healing: %d\n", i + 1, items[i].name, items[i].attack, items[i].healing);
    }
}

void useItem(Player *p, Item *item) {
    if (item->healing > 0) {
        heal(p);
    } else {
        p->attackPower += item->attack;
        printf("%s equips %s! Attack power is now %d.\n", p->name, item->name, p->attackPower);
    }
}

int main() {
    srand(time(NULL));
    Player player;
    Enemy enemies[MAX_ENEMIES];
    Item items[2];
    int numEnemies = MAX_ENEMIES;
    
    initPlayer(&player);
    for (int i = 0; i < numEnemies; i++) {
        initEnemy(&enemies[i], i);
    }
    
    generateItems(items);
    
    while (1) {
        displayStats(&player);
        displayEnemyStats(&enemies[0]);
        displayItems(items);
        
        printf("What would you like to do? (1: Attack, 2: Use Item, 3: Exit) ");
        int action;
        scanf("%d", &action);
        getchar(); // Consume newline
        
        if (action == 1) {
            if (!attack(&enemies[0], &player)) {
                printf("%s has been defeated!\n", enemies[0].name);
                break;
            }
            if (!enemyAttack(&enemies[0], &player)) {
                printf("%s has been defeated!\n", player.name);
                break;
            }
        } else if (action == 2) {
            int itemChoice;
            printf("Choose an item to use (1 or 2): ");
            scanf("%d", &itemChoice);
            getchar(); // Consume newline
            if (itemChoice > 0 && itemChoice <= 2) {
                useItem(&player, &items[itemChoice - 1]);
            } else {
                printf("Invalid item choice.\n");
            }
        } else if (action == 3) {
            printf("Exiting game. Goodbye!\n");
            break;
        } else {
            printf("Invalid action.\n");
        }
    }
    
    return 0;
}