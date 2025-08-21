//Falcon-180B DATASET v1.0 Category: Table Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[20];
    int health;
    int attack;
    int defense;
} Character;

void generate_character(Character* c) {
    sprintf(c->name, "Sir %d", rand() % 1000);
    c->health = rand() % 50 + 1;
    c->attack = rand() % 20 + 1;
    c->defense = rand() % 20 + 1;
}

int attack(Character attacker, Character defender) {
    int damage = attacker.attack - defender.defense;
    if (damage > 0) {
        defender.health -= damage;
        printf("%s attacks %s for %d damage!\n", attacker.name, defender.name, damage);
    } else {
        printf("%s's attack was blocked by %s's defense.\n", attacker.name, defender.name);
    }
    return damage;
}

int main() {
    srand(time(NULL));

    Character player;
    generate_character(&player);

    Character enemy;
    generate_character(&enemy);

    while (player.health > 0 && enemy.health > 0) {
        printf("Round %d\n", rand() % 10 + 1);
        int player_damage = attack(player, enemy);
        int enemy_damage = attack(enemy, player);

        printf("Player has %d health left.\n", player.health);
        printf("Enemy has %d health left.\n\n", enemy.health);

        if (player.health <= 0) {
            printf("You have been defeated by the enemy.\n");
            break;
        } else if (enemy.health <= 0) {
            printf("You have defeated the enemy!\n");
            break;
        }
    }

    return 0;
}