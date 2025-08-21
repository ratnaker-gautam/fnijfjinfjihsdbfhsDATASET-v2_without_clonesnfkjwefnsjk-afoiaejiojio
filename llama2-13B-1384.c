//LLAMA2-13B DATASET v1.0 Category: Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAX_NUM_OF_ELEMENTS 10000

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} person_t;

typedef struct {
    person_t persons[MAX_NUM_OF_ELEMENTS];
    int num_of_elements;
} family_t;

void init_family(family_t *family) {
    int i;
    for (i = 0; i < MAX_NUM_OF_ELEMENTS; i++) {
        family->persons[i].name[0] = '\0';
        family->persons[i].age = rand() % 100 + 1;
    }
    family->num_of_elements = 0;
}

void add_person(family_t *family, const char *name, int age) {
    int i;
    for (i = 0; i < family->num_of_elements; i++) {
        if (strcmp(family->persons[i].name, name) == 0) {
            // Name already exists, do nothing
            return;
        }
    }
    if (family->num_of_elements == MAX_NUM_OF_ELEMENTS) {
        // Family is full, do nothing
        return;
    }
    strcpy(family->persons[family->num_of_elements].name, name);
    family->persons[family->num_of_elements].age = age;
    family->num_of_elements++;
}

void print_family(family_t *family) {
    int i;
    for (i = 0; i < family->num_of_elements; i++) {
        printf("%d. %s (%d years old)\n", i + 1, family->persons[i].name, family->persons[i].age);
    }
}

int main() {
    family_t family;
    init_family(&family);

    // Add some people
    add_person(&family, "Alice", 25);
    add_person(&family, "Bob", 30);
    add_person(&family, "Charlie", 35);

    // Print the family
    print_family(&family);

    return 0;
}