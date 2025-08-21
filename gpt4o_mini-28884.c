//GPT-4o-mini DATASET v1.0 Category: Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_MONSTERS 5

typedef struct {
    char name[20];
    int health;
    int attack;
} Character;

typedef struct {
    char name[20];
    int health;
    int damage;
} Monster;

void displayCharacterStatus(Character player) {
    printf("%s's Health: %d\n", player.name, player.health);
}

void displayMonsterStatus(Monster monsters[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s's Health: %d\n", monsters[i].name, monsters[i].health);
    }
}

int playerAttack(Character *player, Monster *monster) {
    printf("%s attacks %s!\n", player->name, monster->name);
    monster->health -= player->attack;
    if (monster->health < 0) {
        monster->health = 0;
    }
    return monster->health;
}

int monsterAttack(Character *player, Monster *monster) {
    printf("%s attacks %s!\n", monster->name, player->name);
    player->health -= monster->damage;
    if (player->health < 0) {
        player->health = 0;
    }
    return player->health;
}

void initializeMonsters(Monster monsters[]) {
    const char *names[] = {"Goblin", "Orc", "Troll", "Wraith", "Dragon"};
    for (int i = 0; i < MAX_MONSTERS; i++) {
        strncpy(monsters[i].name, names[i], 20);
        monsters[i].health = 50 + rand() % 51; // Health between 50 and 100
        monsters[i].damage = 5 + rand() % 11; // Damage between 5 and 15
    }
}

int main() {
    srand(time(NULL));

    Character player;
    strcpy(player.name, "Arthur");
    player.health = MAX_HEALTH;
    player.attack = 10;

    Monster monsters[MAX_MONSTERS];
    initializeMonsters(monsters);
    
    int monstersAlive = MAX_MONSTERS;

    printf("Welcome brave knight, %s!\n", player.name);
    printf("Your quest is to defeat the monsters in the realm!\n\n");

    while (player.health > 0 && monstersAlive > 0) {
        printf("Current Status:\n");
        displayCharacterStatus(player);
        displayMonsterStatus(monsters, MAX_MONSTERS);
        
        printf("\nChoose your target (0-%d) or type -1 to flee: ", MAX_MONSTERS - 1);
        int target;
        scanf("%d", &target);
        
        if (target == -1) {
            printf("%s fled from the battle!\n", player.name);
            break;
        }

        if (target >= 0 && target < MAX_MONSTERS && monsters[target].health > 0) {
            if (playerAttack(&player, &monsters[target]) <= 0) {
                printf("%s has defeated %s!\n", player.name, monsters[target].name);
                monsters[target].health = 0; // Marking monster as dead
                monstersAlive--;
            }
            // Monsters retaliate
            for (int i = 0; i < MAX_MONSTERS; i++) {
                if (monsters[i].health > 0) {
                    if (monsterAttack(&player, &monsters[i]) <= 0) {
                        printf("%s has succumbed to the battle!\n", player.name);
                        break;
                    }
                }
            }
        } else {
            printf("Invalid target or target already defeated!\n");
        }
        printf("\n");
    }

    if (player.health > 0) {
        printf("%s emerged victorious!\n", player.name);
    } else {
        printf("%s has fallen in battle. The kingdom mourns...\n", player.name);
    }
    
    return 0;
}