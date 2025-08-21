//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_ADDR_LEN 40

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDR_LEN];
} person;

person *create_person(void);
void print_person(person *p);
void free_person(person *p);

int main(void) {
    person *p;

    // Create a person
    p = create_person();
    if (p == NULL) {
        printf("Shocked! Creation of person failed!\n");
        return 1;
    }

    // Print the person's information
    print_person(p);

    // Free the person
    free_person(p);

    return 0;
}

// Create a person
person *create_person(void) {
    person *p = (person *) malloc(sizeof(person));
    if (p == NULL) {
        printf("Shocked! Memory allocation failed!\n");
        return NULL;
    }

    // Generate a random name
    srand(time(NULL));
    for (int i = 0; i < MAX_NAME_LEN; i++) {
        p->name[i] = 'a' + (rand() % 26);
    }

    // Generate a random address
    for (int i = 0; i < MAX_ADDR_LEN; i++) {
        p->address[i] = 'a' + (rand() % 26);
    }

    return p;
}

// Print a person's information
void print_person(person *p) {
    printf("Name: %s\nAddress: %s\n", p->name, p->address);
}

// Free a person
void free_person(person *p) {
    free(p);
}