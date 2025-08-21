//Falcon-180B DATASET v1.0 Category: Memory management ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *name;
    int age;
    int size;
} Person;

Person *create_person(char *name, int age, int size) {
    Person *p = (Person *) malloc(sizeof(Person));
    p->name = (char *) malloc(strlen(name) + 1);
    strcpy(p->name, name);
    p->age = age;
    p->size = size;
    return p;
}

void delete_person(Person *p) {
    free(p->name);
    free(p);
}

int main() {
    int i, j;
    char input[MAX_SIZE];
    Person *people[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        people[i] = NULL;
    }

    while (1) {
        printf("Enter command (create/delete/info/exit): ");
        scanf("%s", input);

        if (strcmp(input, "create") == 0) {
            printf("Enter name: ");
            scanf("%s", input);
            printf("Enter age: ");
            scanf("%d", &j);
            printf("Enter size: ");
            scanf("%d", &j);

            for (i = 0; i < MAX_SIZE; i++) {
                if (people[i] == NULL) {
                    people[i] = create_person(input, j, j*10);
                    break;
                }
            }
        } else if (strcmp(input, "delete") == 0) {
            printf("Enter name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_SIZE; i++) {
                if (people[i]!= NULL && strcmp(people[i]->name, input) == 0) {
                    delete_person(people[i]);
                    people[i] = NULL;
                    break;
                }
            }
        } else if (strcmp(input, "info") == 0) {
            printf("Enter name: ");
            scanf("%s", input);

            for (i = 0; i < MAX_SIZE; i++) {
                if (people[i]!= NULL && strcmp(people[i]->name, input) == 0) {
                    printf("Name: %s\nAge: %d\nSize: %d\n", people[i]->name, people[i]->age, people[i]->size);
                    break;
                }
            }
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}