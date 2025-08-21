//MISTRAL-7B DATASET v1.0 Category: Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int age;
    float height;
} Person;

void printPerson(Person p) {
    printf("%s is %d years old and %0.2f meters tall.\n", p.name, p.age, p.height);
}

void generateRandomPerson(Person *p) {
    time_t t;

    int i;

    t = time(NULL);

    for(i = 0; i < 50; i++) {
        p->name[i] = (char)(rand() % 26 + 'A');
        if(rand() % 2 == 0) p->name[i] = (char)(rand() % 26 + 'a');
        if(i == 49) p->name[i] = '\0';
    }

    p->age = rand() % 120 + 1;
    p->height = (float)rand() / RAND_MAX * 2.0;
}

int main() {
    Person people[MAX_SIZE];
    int i, j;

    srand(time(NULL));

    for(i = 0; i < MAX_SIZE; i++) {
        generateRandomPerson(&people[i]);
        printf("Person %d:\n", i + 1);
        printPerson(people[i]);
    }

    printf("\nFinding person with age > 60:\n");

    for(i = 0; i < MAX_SIZE; i++) {
        if(people[i].age > 60) {
            j = i;
            break;
        }
    }

    if(i == MAX_SIZE) {
        printf("No person with age > 60 found.\n");
    } else {
        printPerson(people[j]);
    }

    free(people);

    return 0;
}