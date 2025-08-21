//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define NUM_CONSPIRACIES 10

void generate_conspiracy(char* conspiracy, int length) {
    const char* nouns[] = {"government", "aliens", "illuminati", "big pharma", "reptilians", "deep state", "secret society", "elites", "corporations", "globalists"};
    const char* verbs[] = {"control", "manipulate", "suppress", "hide", "cover up", "conspire", "plot", "scheme", "engineer", "orchestrate"};
    const char* prepositions[] = {"with", "and", "using", "through", "by", "for", "in", "on", "over", "under"};
    const char* articles[] = {"the", "a", "an"};

    srand(time(NULL));
    int num_words = rand() % 3 + 2; // generate 2-4 word conspiracy

    conspiracy[0] = '\0';
    for (int i = 0; i < num_words; i++) {
        int word_type = rand() % 3; // choose noun, verb, or preposition
        switch (word_type) {
            case 0:
                strcat(conspiracy, articles[rand() % 3]);
                strcat(conspiracy, " ");
                strcat(conspiracy, nouns[rand() % 10]);
                break;
            case 1:
                strcat(conspiracy, " ");
                strcat(conspiracy, verbs[rand() % 10]);
                strcat(conspiracy, " ");
                strcat(conspiracy, articles[rand() % 3]);
                strcat(conspiracy, " ");
                strcat(conspiracy, nouns[rand() % 10]);
                break;
            case 2:
                strcat(conspiracy, " ");
                strcat(conspiracy, prepositions[rand() % 10]);
                strcat(conspiracy, " ");
                strcat(conspiracy, articles[rand() % 3]);
                strcat(conspiracy, " ");
                strcat(conspiracy, nouns[rand() % 10]);
                break;
        }
        if (i < num_words - 1) {
            strcat(conspiracy, ", ");
        }
    }

    printf("%s\n", conspiracy);
}

int main() {
    char conspiracies[NUM_CONSPIRACIES][MAX_CONSPIRACY_LENGTH];

    for (int i = 0; i < NUM_CONSPIRACIES; i++) {
        generate_conspiracy(conspiracies[i], rand() % MAX_CONSPIRACY_LENGTH + 1);
    }

    return 0;
}