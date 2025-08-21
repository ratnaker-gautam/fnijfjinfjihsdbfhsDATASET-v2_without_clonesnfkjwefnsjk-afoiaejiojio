//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char name[MAX_WORD_LENGTH];
    int id;
} Person;

typedef struct {
    char name[MAX_WORD_LENGTH];
    int id;
    int num_connections;
    Person *connections[MAX_CONSPIRACIES];
} Conspirator;

void generate_random_name(char *name) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        name[i] = 'A' + rand() % 26;
    }
    name[MAX_WORD_LENGTH - 1] = '\0';
}

int main() {
    srand(time(NULL));

    int num_conspiracies = rand() % MAX_CONSPIRACIES + 1;
    Conspirator conspiracies[num_conspiracies];

    int num_people = rand() % MAX_CONSPIRACIES + 1;
    Person people[num_people];

    int i, j, k;
    for (i = 0; i < num_people; i++) {
        generate_random_name(people[i].name);
        people[i].id = i;
    }

    for (i = 0; i < num_conspiracies; i++) {
        generate_random_name(conspiracies[i].name);
        conspiracies[i].id = i;
        conspiracies[i].num_connections = rand() % num_people + 1;
        for (j = 0; j < conspiracies[i].num_connections; j++) {
            conspiracies[i].connections[j] = &people[rand() % num_people];
        }
    }

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Today's theory involves %d conspiracies and %d people.\n", num_conspiracies, num_people);

    for (i = 0; i < num_conspiracies; i++) {
        printf("\nConspiracy %d: %s\n", conspiracies[i].id, conspiracies[i].name);
        for (j = 0; j < conspiracies[i].num_connections; j++) {
            printf("\t%s (%d)\n", conspiracies[i].connections[j]->name, conspiracies[i].connections[j]->id);
        }
    }

    return 0;
}