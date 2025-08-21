//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    char name[20];
    int hp;
} Character;

void srandinit() {
    srand(time(NULL));
}

int randint(int min, int max) {
    return rand() % (max - min + 1) + min;
}

Character player = {"Player", 10};
Character monster = {"Monster", 5};

void print_stats(Character c) {
    printf("Name: %s, HP: %d\n", c.name, c.hp);
}

void attack(Character* attacker, Character* defender, int damage) {
    defender->hp -= damage;
    printf("%s attacks %s for %d damage!\n", attacker->name, defender->name, damage);
}

void battle(Character* attacker, Character* defender) {
    int damage = randint(1, 3);
    attack(attacker, defender, damage);
    if (defender->hp <= 0) {
        printf("%s has defeated %s!\n", attacker->name, defender->name);
        return;
    }

    damage = randint(1, 2);
    attack(defender, attacker, damage);
    if (attacker->hp <= 0) {
        printf("%s has defeated %s!\n", defender->name, attacker->name);
    }
}

int main() {
    srandinit();

    while (player.hp > 0 && monster.hp > 0) {
        print_stats(player);
        print_stats(monster);
        battle(&player, &monster);
    }

    return 0;
}