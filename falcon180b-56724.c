//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy_theories() {
    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].name = malloc(50 * sizeof(char));
        conspiracies[i].description = malloc(200 * sizeof(char));

        sprintf(conspiracies[i].name, "Conspiracy Theory #%d", i + 1);
        sprintf(conspiracies[i].description,
                "In the year %d, a group of %s gathered in secret to plan %s. Their plan involved %s and was funded by %s. Despite their best efforts, the plan was foiled by %s. However, some believe that the plan is still in motion and that %s will eventually succeed.",
                rand() % 1000 + 1,
                rand() % 2? "aliens" : "government officials",
                rand() % 2? "world domination" : "time travel",
                rand() % 2? "advanced technology" : "magic",
                rand() % 2? "foreign powers" : "secret societies",
                rand() % 2? "heroic individuals" : "divine intervention",
                rand() % 2? "the conspirators" : "their enemies");
    }
}

void print_conspiracy_theory(int index) {
    printf("Conspiracy Theory #%d:\n", index + 1);
    printf("Name: %s\n", conspiracies[index].name);
    printf("Description: %s\n\n", conspiracies[index].description);
}

int main() {
    srand(time(NULL));
    generate_conspiracy_theories();

    int choice;
    do {
        printf("Enter the number of the conspiracy theory you want to read (1-%d): ", MAX_CONSPIRACIES);
        scanf("%d", &choice);
        print_conspiracy_theory(choice - 1);
    } while (choice >= 1 && choice <= MAX_CONSPIRACIES);

    return 0;
}