//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_CONSPIRACY_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char *name;
    char *description;
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];
int num_conspiracies = 0;

void generate_conspiracy(char *name, char *description) {
    conspiracies[num_conspiracies].name = name;
    conspiracies[num_conspiracies].description = description;
    num_conspiracies++;
}

void generate_random_conspiracy() {
    char *noun1 = "government";
    char *noun2 = "aliens";
    char *verb = "control";
    char *adjective = "secret";

    char conspiracy_name[MAX_CONSPIRACY_LENGTH];
    char conspiracy_description[MAX_CONSPIRACY_LENGTH];

    sprintf(conspiracy_name, "%s %s %s %s", noun1, adjective, noun2, verb);
    sprintf(conspiracy_description, "It is believed that the %s is being controlled by %s in a %s manner. This has led to widespread speculation about the true nature of %s and their intentions towards humanity.", noun2, noun1, adjective, noun1);

    generate_conspiracy(conspiracy_name, conspiracy_description);
}

void print_conspiracies() {
    for (int i = 0; i < num_conspiracies; i++) {
        printf("Conspiracy #%d:\n", i + 1);
        printf("Name: %s\n", conspiracies[i].name);
        printf("Description: %s\n\n", conspiracies[i].description);
    }
}

int main(void) {
    srand(time(NULL));

    generate_random_conspiracy();
    print_conspiracies();

    return 0;
}