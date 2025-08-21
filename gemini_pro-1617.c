//GEMINI-pro DATASET v1.0 Category: Educational ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAverns 10
#define Wrinklers 5

typedef struct {
    int gold;
    int health;
    int strength;
    int dexterity;
    int intelligence;
    int charisma;
} Stats;

typedef struct {
    char *name;
    Stats stats;
} Player;

typedef struct {
    char *name;
    int gold;
    int health;
    int damage;
} Enemy;

void createPlayer(Player *player) {
    printf("Enter thy name, valiant adventurer: ");
    scanf("%s", player->name);

    printf("Now, let us delve into thy stats:\n");

    printf("Gold: ");
    scanf("%d", &player->stats.gold);

    printf("Health: ");
    scanf("%d", &player->stats.health);

    printf("Strength: ");
    scanf("%d", &player->stats.strength);

    printf("Dexterity: ");
    scanf("%d", &player->stats.dexterity);

    printf("Intelligence: ");
    scanf("%d", &player->stats.intelligence);

    printf("Charisma: ");
    scanf("%d", &player->stats.charisma);

    printf("May thy stats serve thee well on thy perilous journey!\n");
}

void createEnemy(Enemy *enemy) {
    char *names[] = {"Goblin", "Orc", "Troll", "Dragon"};

    enemy->name = names[rand() % 4];

    enemy->gold = rand() % 100;

    enemy->health = rand() % 100;

    enemy->damage = rand() % 10;
}

void printPlayer(Player *player) {
    printf("Name: %s\n", player->name);
    printf("Gold: %d\n", player->stats.gold);
    printf("Health: %d\n", player->stats.health);
    printf("Strength: %d\n", player->stats.strength);
    printf("Dexterity: %d\n", player->stats.dexterity);
    printf("Intelligence: %d\n", player->stats.intelligence);
    printf("Charisma: %d\n", player->stats.charisma);
}

void printEnemy(Enemy *enemy) {
    printf("Name: %s\n", enemy->name);
    printf("Gold: %d\n", enemy->gold);
    printf("Health: %d\n", enemy->health);
    printf("Damage: %d\n", enemy->damage);
}

void battle(Player *player, Enemy *enemy) {
    int playerTurn = 1;

    while (player->stats.health > 0 && enemy->health > 0) {
        if (playerTurn) {
            printf("Thy turn, %s!\n", player->name);

            int choice;

            printf("1. Attack\n2. Heal\n3. Flee\n");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    enemy->health -= player->stats.strength;
                    printf("Thou hast struck the enemy for %d damage!\n", player->stats.strength);
                    break;

                case 2:
                    player->stats.health += player->stats.intelligence;
                    printf("Thou hast healed thyself for %d health!\n", player->stats.intelligence);
                    break;

                case 3:
                    printf("Thou hast fled the battle!\n");
                    return;
            }
        } else {
            printf("The enemy's turn!\n");

            enemy->damage -= player->stats.dexterity;
            player->stats.health -= enemy->damage;

            printf("The enemy has struck thee for %d damage!\n", enemy->damage);
        }

        playerTurn = !playerTurn;
    }

    if (player->stats.health > 0) {
        printf("Thou hast defeated the enemy!\n");
        player->stats.gold += enemy->gold;
        printf("Thou hast looted %d gold from the enemy's corpse!\n", enemy->gold);
    } else {
        printf("Thou hast been slain by the enemy!\n");
    }
}

void enterTavern(Player *player) {
    printf("Welcome to the tavern, fair traveler!\n");

    int choice;

    printf("1. Buy a drink\n2. Gamble\n3. Talk to the locals\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            player->stats.health += 10;
            player->stats.gold -= 10;
            printf("Thou hast bought a drink and thy health has been restored by 10.\n");
            break;

        case 2:
            int bet;

            printf("How much gold wouldst thou like to bet? ");
            scanf("%d", &bet);

            if (rand() % 2) {
                player->stats.gold += bet * 2;
                printf("Thou hast won the gamble and doubled thy bet!\n");
            } else {
                player->stats.gold -= bet;
                printf("Thou hast lost the gamble and lost thy bet.\n");
            }
            break;

        case 3:
            printf("The locals greet thee with a hearty cheer!\n");
            break;
    }
}

void main() {
    srand(time(NULL));

    Player player;
    Enemy enemy;

    createPlayer(&player);

    int choice;

    while (1) {
        printf("What wouldst thou like to do, %s?\n", player.name);
        printf("1. Enter a tavern\n2. Battle a foe\n3. Rest\n4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                enterTavern(&player);
                break;

            case 2:
                createEnemy(&enemy);
                printEnemy(&enemy);
                battle(&player, &enemy);
                break;

            case 3:
                player.stats.health = player.stats.health + 10;
                printf("Thou hast rested and thy health has been restored by 10.\n");
                break;

            case 4:
                printf("Farewell, brave adventurer!\n");
                return;
        }
    }
}