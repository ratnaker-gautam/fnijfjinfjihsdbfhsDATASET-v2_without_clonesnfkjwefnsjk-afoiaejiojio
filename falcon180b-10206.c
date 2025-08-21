//Falcon-180B DATASET v1.0 Category: Educational ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10
#define MAX_STRING 100

typedef struct {
    char name[MAX_STRING];
    int age;
    int skill;
} Character;

void generate_character(Character* c) {
    strcpy(c->name, "Cyberpunk");
    c->age = rand() % 100;
    c->skill = rand() % 100;
}

int compare_characters(const void* a, const void* b) {
    const Character* c1 = a;
    const Character* c2 = b;

    if (c1->skill > c2->skill) {
        return 1;
    } else if (c1->skill < c2->skill) {
        return -1;
    } else {
        return 0;
    }
}

void print_character(const Character* c) {
    printf("Name: %s\n", c->name);
    printf("Age: %d\n", c->age);
    printf("Skill: %d\n", c->skill);
}

int main() {
    srand(time(NULL));

    Character characters[SIZE];

    for (int i = 0; i < SIZE; i++) {
        generate_character(&characters[i]);
    }

    qsort(characters, SIZE, sizeof(Character), compare_characters);

    for (int i = 0; i < SIZE; i++) {
        print_character(&characters[i]);
    }

    return 0;
}