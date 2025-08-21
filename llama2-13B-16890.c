//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KINGDOM_SIZE 1024
#define CASTLE_SIZE 64

typedef struct {
    char name[20];
    int age;
} knight;

typedef struct {
    knight knights[KINGDOM_SIZE];
    char castle[CASTLE_SIZE];
} kingdom;

void initialize_kingdom(kingdom *k) {
    int i;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        strcpy(k->knights[i].name, "Sir Nobody");
        k->knights[i].age = 0;
    }
    strcpy(k->castle, "A mighty fortress");
}

void add_knight(kingdom *k, char *name) {
    int i;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        if (strcmp(k->knights[i].name, name) == 0) {
            break;
        }
    }
    if (i == KINGDOM_SIZE) {
        printf("The kingdom is full, cannot add another knight!\n");
        return;
    }
    strcpy(k->knights[i].name, name);
    k->knights[i].age = 0;
}

void train_knight(kingdom *k, int age) {
    int i;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        if (k->knights[i].age < age) {
            k->knights[i].age += age;
            break;
        }
    }
    if (i == KINGDOM_SIZE) {
        printf("All knights have reached the maximum age of 100, cannot train anymore!\n");
        return;
    }
}

void attack_enemy(kingdom *k, char *enemy) {
    int i;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        if (strcmp(k->knights[i].name, enemy) == 0) {
            break;
        }
    }
    if (i == KINGDOM_SIZE) {
        printf("No knight found, cannot attack!\n");
        return;
    }
    k->knights[i].age -= 10;
    if (k->knights[i].age < 0) {
        k->knights[i].age = 0;
    }
}

void print_kingdom(kingdom *k) {
    int i;
    for (i = 0; i < KINGDOM_SIZE; i++) {
        printf("%d. Sir %s, age %d\n", i, k->knights[i].name, k->knights[i].age);
    }
    printf("Castle: %s\n", k->castle);
}

int main() {
    kingdom k;
    char name[20];

    initialize_kingdom(&k);

    add_knight(&k, "Sir Lancelot");
    add_knight(&k, "Sir Gawain");
    add_knight(&k, "Sir Percival");

    train_knight(&k, 20);
    train_knight(&k, 30);
    train_knight(&k, 40);

    attack_enemy(&k, "Sir Mordred");

    print_kingdom(&k);

    return 0;
}