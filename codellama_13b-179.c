//Code Llama-13B DATASET v1.0 Category: Procedural Space Adventure ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ITEMS 10
#define MAX_ROOMS 10

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int health;
    int mana;
    int attack;
    int defense;
} Player;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int health;
    int mana;
    int attack;
    int defense;
} Monster;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int health;
    int mana;
    int attack;
    int defense;
    int gold;
    int experience;
} NPC;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int health;
    int mana;
    int attack;
    int defense;
    int experience;
    int gold;
} Item;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int health;
    int mana;
    int attack;
    int defense;
    int experience;
    int gold;
    int room_id;
} Room;

void init_player(Player* player) {
    player->id = 0;
    strcpy(player->name, "Player");
    player->health = 100;
    player->mana = 100;
    player->attack = 10;
    player->defense = 10;
}

void init_monster(Monster* monster) {
    monster->id = 0;
    strcpy(monster->name, "Goblin");
    monster->health = 100;
    monster->mana = 100;
    monster->attack = 10;
    monster->defense = 10;
}

void init_npc(NPC* npc) {
    npc->id = 0;
    strcpy(npc->name, "Merchant");
    npc->health = 100;
    npc->mana = 100;
    npc->attack = 10;
    npc->defense = 10;
    npc->gold = 100;
    npc->experience = 10;
}

void init_item(Item* item) {
    item->id = 0;
    strcpy(item->name, "Health Potion");
    item->health = 20;
    item->mana = 0;
    item->attack = 0;
    item->defense = 0;
    item->experience = 0;
    item->gold = 50;
}

void init_room(Room* room) {
    room->id = 0;
    strcpy(room->name, "Town Square");
    room->health = 100;
    room->mana = 100;
    room->attack = 10;
    room->defense = 10;
    room->experience = 10;
    room->gold = 100;
    room->room_id = 0;
}

void print_player(Player* player) {
    printf("Player:\n");
    printf("Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Mana: %d\n", player->mana);
    printf("Attack: %d\n", player->attack);
    printf("Defense: %d\n", player->defense);
}

void print_monster(Monster* monster) {
    printf("Monster:\n");
    printf("Name: %s\n", monster->name);
    printf("Health: %d\n", monster->health);
    printf("Mana: %d\n", monster->mana);
    printf("Attack: %d\n", monster->attack);
    printf("Defense: %d\n", monster->defense);
}

void print_npc(NPC* npc) {
    printf("NPC:\n");
    printf("Name: %s\n", npc->name);
    printf("Health: %d\n", npc->health);
    printf("Mana: %d\n", npc->mana);
    printf("Attack: %d\n", npc->attack);
    printf("Defense: %d\n", npc->defense);
    printf("Gold: %d\n", npc->gold);
    printf("Experience: %d\n", npc->experience);
}

void print_item(Item* item) {
    printf("Item:\n");
    printf("Name: %s\n", item->name);
    printf("Health: %d\n", item->health);
    printf("Mana: %d\n", item->mana);
    printf("Attack: %d\n", item->attack);
    printf("Defense: %d\n", item->defense);
    printf("Gold: %d\n", item->gold);
    printf("Experience: %d\n", item->experience);
}

void print_room(Room* room) {
    printf("Room:\n");
    printf("Name: %s\n", room->name);
    printf("Health: %d\n", room->health);
    printf("Mana: %d\n", room->mana);
    printf("Attack: %d\n", room->attack);
    printf("Defense: %d\n", room->defense);
    printf("Gold: %d\n", room->gold);
    printf("Experience: %d\n", room->experience);
    printf("Room ID: %d\n", room->room_id);
}

int main() {
    Player player;
    Monster monster;
    NPC npc;
    Item item;
    Room room;

    init_player(&player);
    init_monster(&monster);
    init_npc(&npc);
    init_item(&item);
    init_room(&room);

    print_player(&player);
    print_monster(&monster);
    print_npc(&npc);
    print_item(&item);
    print_room(&room);

    return 0;
}