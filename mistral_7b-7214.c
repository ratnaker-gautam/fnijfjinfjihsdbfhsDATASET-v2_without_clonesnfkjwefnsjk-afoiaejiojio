//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ELITE(x) (x % 3 == 0 || x % 5 == 0)

typedef struct {
    char name[50];
    int age;
    int height;
    int weight;
    int is_alien;
} Person;

void generate_conspiracy_theory(Person p) {
    int i;
    char theory[100];

    strcpy(theory, "Rumor has it that ");

    if (ELITE(p.age)) {
        strcat(theory, "the ");
        strcat(theory, p.name);
        strcat(theory, " is a member of the Illuminati.\n");
    }

    if (ELITE(p.height)) {
        if (strlen(theory) > 0) strcat(theory, ",\n");
        strcat(theory, "the ");
        strcat(theory, p.name);
        strcat(theory, " has unusual height due to extraterrestrial origins.\n");
    }

    if (ELITE(p.weight)) {
        if (strlen(theory) > 0) strcat(theory, ",\n");
        strcat(theory, "the ");
        strcat(theory, p.name);
        strcat(theory, " weighs too much for a human, it's a cover-up!\n");
    }

    if (p.is_alien) {
        if (strlen(theory) > 0) strcat(theory, ",\n");
        strcat(theory, "the ");
        strcat(theory, p.name);
        strcat(theory, " is not from this planet, the government knows!\n");
    }

    printf("%s", theory);
}

int main() {
    srand(time(NULL));
    Person p;

    strcpy(p.name, "John Doe");
    p.age = rand() % 100 + 1;
    p.height = rand() % 10 + 180;
    p.weight = rand() % 100 + 50;
    p.is_alien = rand() % 2;

    generate_conspiracy_theory(p);

    return 0;
}