//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[20];
    int age;
    int skill;
} Cyberpunk;

void create_database(Cyberpunk* database, int size) {
    for (int i = 0; i < size; i++) {
        database[i].id = i;
        sprintf(database[i].name, "Cyberpunk %d", i + 1);
        database[i].age = rand() % 50 + 18;
        database[i].skill = rand() % 100;
    }
}

void print_database(Cyberpunk* database, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d: %s (%d years old, skill %d)\n", database[i].id, database[i].name, database[i].age, database[i].skill);
    }
}

bool compare_skill(const void* a, const void* b) {
    Cyberpunk* cyberpunk_a = (Cyberpunk*)a;
    Cyberpunk* cyberpunk_b = (Cyberpunk*)b;

    if (cyberpunk_a->skill > cyberpunk_b->skill) {
        return true;
    } else if (cyberpunk_a->skill < cyberpunk_b->skill) {
        return false;
    } else {
        return cyberpunk_a->id > cyberpunk_b->id;
    }
}

void sort_database(Cyberpunk* database, int size) {
    qsort(database, size, sizeof(Cyberpunk), compare_skill);
}

int main() {
    srand(time(NULL));

    Cyberpunk database[MAX_SIZE];
    int size = rand() % MAX_SIZE + 1;

    create_database(database, size);
    printf("Unsorted database:\n");
    print_database(database, size);

    sort_database(database, size);
    printf("\nSorted by skill:\n");
    print_database(database, size);

    return 0;
}