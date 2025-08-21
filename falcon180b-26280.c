//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100

// Function to generate a random conspiracy theory
void generate_conspiracy_theory(char* theory) {
    const char* nouns[] = {"government", "aliens", "illuminati", "big pharma", "deep state", "reptilians", "freemasons"};
    const char* verbs[] = {"controls", "manipulates", "suppresses", "engineers", "manufactures", "orchestrates", "dominates"};
    const char* adjectives[] = {"secret", "hidden", "covert", "clandestine", "shadowy", "sinister", "malevolent"};

    srand(time(NULL));

    // Pick a random noun
    int noun_index = rand() % sizeof(nouns) / sizeof(nouns[0]);
    strncpy(theory, nouns[noun_index], MAX_CONSPIRACY_LENGTH);

    // Add a random verb
    int verb_index = rand() % sizeof(verbs) / sizeof(verbs[0]);
    strncat(theory, " ", MAX_CONSPIRACY_LENGTH - strlen(theory));
    strncat(theory, verbs[verb_index], MAX_CONSPIRACY_LENGTH - strlen(theory));

    // Add a random adjective
    int adjective_index = rand() % sizeof(adjectives) / sizeof(adjectives[0]);
    strncat(theory, " ", MAX_CONSPIRACY_LENGTH - strlen(theory));
    strncat(theory, adjectives[adjective_index], MAX_CONSPIRACY_LENGTH - strlen(theory));

    // Add a random target
    int target_index = rand() % 3;
    switch (target_index) {
        case 0:
            strncat(theory, " our thoughts", MAX_CONSPIRACY_LENGTH - strlen(theory));
            break;
        case 1:
            strncat(theory, " the weather", MAX_CONSPIRACY_LENGTH - strlen(theory));
            break;
        case 2:
            strncat(theory, " global events", MAX_CONSPIRACY_LENGTH - strlen(theory));
            break;
    }

    theory[MAX_CONSPIRACY_LENGTH - 1] = '\0';
}

int main() {
    char theory[MAX_CONSPIRACY_LENGTH];

    for (int i = 0; i < 10; i++) {
        generate_conspiracy_theory(theory);
        printf("%s\n", theory);
    }

    return 0;
}