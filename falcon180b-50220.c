//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_WORDS 50
#define MAX_LENGTH 20

typedef struct {
    char *name;
    char *description;
    int evidence;
} Theory;

void generate_theory(Theory *theory) {
    char *words[MAX_WORDS];
    int num_words = 0;
    int i;

    srand(time(NULL));
    for (i = 0; i < MAX_WORDS; i++) {
        words[i] = malloc(MAX_LENGTH * sizeof(char));
        sprintf(words[i], "%d", rand() % 1000);
        num_words++;
    }

    theory->name = malloc(MAX_LENGTH * sizeof(char));
    sprintf(theory->name, "The %s Conspiracy", words[0]);

    theory->description = malloc((MAX_LENGTH - strlen(theory->name)) * sizeof(char));
    sprintf(theory->description, "Evidence shows that %s is behind a massive conspiracy involving %s.", words[0], words[1]);

    theory->evidence = rand() % 10;
}

void print_theory(Theory *theory) {
    printf("Name: %s\n", theory->name);
    printf("Description: %s\n", theory->description);
    printf("Evidence: %d\n\n", theory->evidence);
}

int main() {
    Theory theories[MAX_THEORIES];
    int num_theories = 0;

    srand(time(NULL));
    while (num_theories < MAX_THEORIES) {
        generate_theory(&theories[num_theories]);
        num_theories++;
    }

    int choice;
    do {
        printf("Choose a theory to examine:\n");
        for (int i = 0; i < num_theories; i++) {
            printf("%d. %s\n", i + 1, theories[i].name);
        }
        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= num_theories) {
            print_theory(&theories[choice - 1]);
        }

    } while (choice!= 0);

    return 0;
}