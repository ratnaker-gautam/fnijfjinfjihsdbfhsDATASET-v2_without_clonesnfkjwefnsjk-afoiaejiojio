//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *name;
    int age;
} person_t;

void sort_people(person_t *people, int count) {
    int i, j, min_idx;
    char min_name[MAX_LENGTH];
    int min_age;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(people[i].name, people[j].name) > 0) {
                min_idx = i;
                strcpy(min_name, people[i].name);
                min_age = people[i].age;

                people[i].name = people[j].name;
                people[i].age = people[j].age;

                people[j].name = min_name;
                people[j].age = min_age;
            }
        }
    }
}

int main() {
    person_t people[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28}
    };

    int count = sizeof(people) / sizeof(people[0]);

    sort_people(people, count);

    for (int i = 0; i < count; i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
    }

    return 0;
}