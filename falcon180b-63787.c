//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000

// Function prototypes
void generate_conspiracy(char* conspiracy, int length);
void print_conspiracy(char* conspiracy);

int main() {
    srand(time(0));

    char conspiracies[MAX_CONSPIRACIES][MAX_WORDS];
    int num_conspiracies = 0;

    while (num_conspiracies < MAX_CONSPIRACIES) {
        generate_conspiracy(conspiracies[num_conspiracies], rand() % 50 + 10);
        num_conspiracies++;
    }

    for (int i = 0; i < num_conspiracies; i++) {
        printf("Conspiracy #%d:\n", i + 1);
        print_conspiracy(conspiracies[i]);
        printf("\n");
    }

    return 0;
}

void generate_conspiracy(char* conspiracy, int length) {
    const char* nouns[] = {"government", "aliens", "illuminati", "reptilians", "freemasons", "deep state", "big pharma", "corporations", "elites", "secret societies"};
    const char* verbs[] = {"control", "manipulate", "suppress", "cover up", "enslave", "brainwash", "exploit", "deceive", "conspire", "dominate"};
    const char* adjectives[] = {"sinister", "malevolent", "nefarious", "shadowy", "clandestine", "hidden", "secret", "covert", "undercover", "classified"};

    conspiracy[0] = '\0';
    for (int i = 0; i < length; i++) {
        int word_type = rand() % 3;
        switch (word_type) {
            case 0:
                strcat(conspiracy, adjectives[rand() % sizeof(adjectives) / sizeof(char*)]);
                strcat(conspiracy, " ");
                break;
            case 1:
                strcat(conspiracy, nouns[rand() % sizeof(nouns) / sizeof(char*)]);
                strcat(conspiracy, " ");
                break;
            case 2:
                strcat(conspiracy, verbs[rand() % sizeof(verbs) / sizeof(char*)]);
                strcat(conspiracy, " ");
                break;
        }
    }

    conspiracy[length - 1] = '\0';
}

void print_conspiracy(char* conspiracy) {
    printf("%s\n", conspiracy);
}