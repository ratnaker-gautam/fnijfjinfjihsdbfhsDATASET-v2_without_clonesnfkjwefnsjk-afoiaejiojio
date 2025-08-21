//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_CONSPIRATORS 50

typedef struct {
    char name[50];
    int involved;
} Conspirator;

void generate_conspiracy(char* conspiracy, int length) {
    srand(time(NULL));
    char* nouns[] = {"government", "aliens", "illuminati", "reptilians", "freemasons", "big pharma", "deep state", "new world order", "globalists", "secret society"};
    char* verbs[] = {"controls", "manipulates", "suppresses", "influences", "dominates", "enslaves", "brainwashes", "conspires", "schemes", "plots"};
    char* prepositions[] = {"in", "with", "through", "by", "for", "against", "over", "under", "behind", "within"};

    int num_nouns = sizeof(nouns)/sizeof(char*);
    int num_verbs = sizeof(verbs)/sizeof(char*);
    int num_prepositions = sizeof(prepositions)/sizeof(char*);

    conspiracy[0] = '\0';
    int i = 0;
    while (i < length) {
        int noun_index = rand() % num_nouns;
        int verb_index = rand() % num_verbs;
        int preposition_index = rand() % num_prepositions;

        strcat(conspiracy, nouns[noun_index]);
        strcat(conspiracy, " ");
        strcat(conspiracy, verbs[verb_index]);
        strcat(conspiracy, " ");
        strcat(conspiracy, prepositions[preposition_index]);
        strcat(conspiracy, " ");

        i += strlen(conspiracy);
    }
}

void generate_conspirators(Conspirator* conspirators, int num_conspirators) {
    srand(time(NULL));
    char* names[] = {"Alex", "Bob", "Charlie", "David", "Emily", "Frank", "Grace", "Hannah", "Isaac", "Jacob", "Katie", "Lucas", "Mia", "Noah", "Olivia", "Peter", "Quinn", "Rachel", "Sam", "Taylor", "Uma", "Victor", "Wendy", "Xander", "Yara", "Zoe"};

    for (int i = 0; i < num_conspirators; i++) {
        int name_index = rand() % sizeof(names)/sizeof(char*);
        strcpy(conspirators[i].name, names[name_index]);
        conspirators[i].involved = rand() % 2;
    }
}

int main() {
    Conspirator conspirators[MAX_CONSPIRATORS];
    int num_conspirators = rand() % MAX_CONSPIRATORS + 1;
    generate_conspirators(conspirators, num_conspirators);

    char conspiracy[MAX_CONSPIRACY_LENGTH];
    int conspiracy_length = rand() % MAX_CONSPIRACY_LENGTH + 1;
    generate_conspiracy(conspiracy, conspiracy_length);

    printf("The %s conspiracy involves the following people:\n", conspiracy);
    for (int i = 0; i < num_conspirators; i++) {
        if (conspirators[i].involved) {
            printf("%s\n", conspirators[i].name);
        }
    }

    return 0;
}