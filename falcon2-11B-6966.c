//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int level;
    int health;
} Player;

typedef struct {
    char name[100];
    int level;
    int health;
} Monster;

void fight(Player *player, Monster *monster) {
    printf("You are fighting %s, a %d level %d HP monster.\n", monster->name, monster->level, monster->health);
    if (player->level >= monster->level) {
        player->health -= monster->health;
        printf("You defeated %s!\n", monster->name);
    } else {
        printf("You were defeated by %s!\n", monster->name);
    }
}

void generate_player(Player *player) {
    printf("You are a %s, a %d level %d HP hero.\n", player->name, player->level, player->health);
}

void generate_monster(Monster *monster) {
    printf("You are fighting %s, a %d level %d HP monster.\n", monster->name, monster->level, monster->health);
}

int main() {
    Player player;
    Monster monster;

    srand(time(NULL));

    player.name[0] = 'A';
    monster.name[0] = 'B';

    player.level = rand() % 10 + 1;
    monster.level = rand() % 10 + 1;

    player.health = rand() % 100 + 100;
    monster.health = rand() % 100 + 100;

    printf("Your name is %s, your level is %d, and your health is %d.\n", player.name, player.level, player.health);
    printf("You are fighting %s, a %d level %d HP monster.\n", monster.name, monster.level, monster.health);

    fight(&player, &monster);

    generate_player(&player);
    generate_monster(&monster);

    return 0;
}