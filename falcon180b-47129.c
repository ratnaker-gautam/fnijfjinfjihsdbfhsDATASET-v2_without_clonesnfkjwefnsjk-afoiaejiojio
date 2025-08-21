//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_STR_LEN 100
#define MAX_THEORIES 50
#define MAX_THEORY_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    char theory[MAX_THEORY_LEN];
} ConspiracyTheorist;

ConspiracyTheorist theorists[MAX_THEORIES];
int numTheorists;

void generateTheory(ConspiracyTheorist* theorist) {
    char* nouns[] = {"government", "aliens", "corporations", "secret societies", "illuminati", "chemtrails", "vaccines", "flat earth", "moon landing", "9/11", "COVID-19"};
    char* verbs[] = {"is controlling", "is hiding", "is manipulating", "is behind", "is responsible for", "caused", "created", "faked", "staged", "planned", "spread"};
    char* prepositions[] = {"the", "a", "this", "that", "these", "those"};

    char theory[MAX_THEORY_LEN];
    sprintf(theory, "%s %s %s %s", prepositions[rand() % 6], nouns[rand() % 11], verbs[rand() % 11], prepositions[rand() % 6]);
    strcpy(theorist->theory, theory);
}

void printTheorist(ConspiracyTheorist* theorist) {
    printf("Name: %s\nTheory: %s\n", theorist->name, theorist->theory);
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_THEORIES; i++) {
        ConspiracyTheorist theorist;
        sprintf(theorist.name, "Theorist %d", i+1);
        generateTheory(&theorist);
        theorists[numTheorists++] = theorist;
    }

    int choice;
    do {
        printf("Random Conspiracy Theory Generator\n");
        printf("1. Generate new theory\n2. Print all theories\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                ConspiracyTheorist theorist;
                sprintf(theorist.name, "Theorist %d", numTheorists+1);
                generateTheory(&theorist);
                theorists[numTheorists++] = theorist;
                break;
            case 2:
                printf("All Theories:\n");
                for (i = 0; i < numTheorists; i++) {
                    printTheorist(&theorists[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}