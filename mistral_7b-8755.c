//MISTRAL-7B DATASET v1.0 Category: Error handling ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
} Person;

void print_error(const char *msg) {
    printf("\n[Error]\n");
    printf("%s\n", msg);
}

Person *create_person(const char *name) {
    Person *person = malloc(sizeof(Person));
    if (person == NULL) {
        print_error("Memory allocation failed");
        return NULL;
    }

    strncpy(person->name, name, MAX_LEN);
    person->age = 0;

    if (strlen(person->name) > MAX_LEN) {
        print_error("Name too long");
        free(person);
        return NULL;
    }

    return person;
}

int main() {
    Person *p;

    printf("\n[Creation]\n");
    p = create_person("John Doe");

    if (p == NULL) {
        printf("\n[Termination]\n");
        return 1;
    }

    printf("\n[Success]\n");
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);

    free(p);

    printf("\n[Destruction]\n");

    return 0;
}