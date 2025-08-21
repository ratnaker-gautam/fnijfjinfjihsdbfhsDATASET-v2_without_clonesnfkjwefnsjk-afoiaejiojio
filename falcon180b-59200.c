//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_CONSPIRACY_WORDS 20
#define MAX_CONSPIRACIES 100

struct conspiracy {
    char text[MAX_CONSPIRACY_LENGTH];
};

void generate_conspiracy(struct conspiracy *conspiracy) {
    char nouns[10][10] = {"illuminati", "government", "aliens", "big pharma", "lizard people", "secret society", "deep state", "new world order", "freemasons", "globalists"};
    char verbs[10][10] = {"control", "manipulate", "enslave", "oppress", "dominate", "suppress", "exploit", "deceive", "enslave", "brainwash"};
    char adjectives[10][10] = {"evil", "sinister", "corrupt", "malevolent", "nefarious", "shadowy", "clandestine", "covert", "unseen", "occult"};

    srand(time(NULL));
    int num_words = rand() % MAX_CONSPIRACY_WORDS + 1;

    strcpy(conspiracy->text, "");

    for (int i = 0; i < num_words; i++) {
        int word_type = rand() % 3;
        switch (word_type) {
            case 0:
                strcat(conspiracy->text, " ");
                strcat(conspiracy->text, nouns[rand() % 10]);
                break;
            case 1:
                strcat(conspiracy->text, " ");
                strcat(conspiracy->text, verbs[rand() % 10]);
                break;
            case 2:
                strcat(conspiracy->text, " ");
                strcat(conspiracy->text, adjectives[rand() % 10]);
                break;
        }
    }

    strcat(conspiracy->text, ".");
}

int main() {
    struct conspiracy conspiracies[MAX_CONSPIRACIES];

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("%s\n", conspiracies[i].text);
    }

    return 0;
}