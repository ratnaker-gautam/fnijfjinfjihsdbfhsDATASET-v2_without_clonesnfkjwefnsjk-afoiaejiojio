//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_DAMAGE 50

struct player {
    int health;
    int damage;
};

struct enemy {
    int health;
    int damage;
};

void init_player(struct player *player) {
    player->health = MAX_HEALTH;
    player->damage = 10;
}

void init_enemy(struct enemy *enemy) {
    enemy->health = MAX_HEALTH;
    enemy->damage = 20;
}

void attack_enemy(struct player *player, struct enemy *enemy) {
    int damage = player->damage;
    enemy->health -= damage;
    printf("You deal %d damage to the enemy!\n", damage);
}

void attack_player(struct enemy *enemy, struct player *player) {
    int damage = enemy->damage;
    player->health -= damage;
    printf("The enemy deals %d damage to you!\n", damage);
}

void heal_player(struct player *player) {
    player->health += 10;
    printf("You heal for %d health!\n", 10);
}

void heal_enemy(struct enemy *enemy) {
    enemy->health += 10;
    printf("The enemy heals for %d health!\n", 10);
}

void game_loop(struct player *player, struct enemy *enemy) {
    int choice;

    printf("You are a brave adventurer, and you have entered a dark cave.\n");
    printf("You see an enemy goblin standing in front of you, ready to attack.\n");
    printf("What do you do?\n");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            attack_enemy(player, enemy);
            break;
        case 2:
            heal_player(player);
            break;
        case 3:
            heal_enemy(enemy);
            break;
        case 4:
            return 0;
    }

    game_loop(player, enemy);
}

int main() {
    struct player player;
    struct enemy enemy;

    init_player(&player);
    init_enemy(&enemy);

    game_loop(&player, &enemy);

    return 0;
}