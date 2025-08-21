//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes(struct fortune fortunes[]);
void print_fortune(struct fortune fortune);

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a number between 1 and %d:\n", NUM_FORTUNES);
    scanf("%d", &choice);

    if (choice >= 1 && choice <= NUM_FORTUNES) {
        print_fortune(fortunes[choice - 1]);
    } else {
        printf("Invalid choice. Goodbye!\n");
    }

    return 0;
}

void generate_fortunes(struct fortune fortunes[]) {
    const char *verbs[] = {"will", "might", "should", "could", "would", "can", "may"};
    const char *adjectives[] = {"happy", "successful", "prosperous", "fortunate", "lucky", "joyous", "blessed"};
    const char *nouns[] = {"life", "future", "destiny", "path", "journey", "endeavors", "ventures"};

    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        int verb_index = rand() % sizeof(verbs) / sizeof(verbs[0]);
        int adjective_index = rand() % sizeof(adjectives) / sizeof(adjectives[0]);
        int noun_index = rand() % sizeof(nouns) / sizeof(nouns[0]);

        sprintf(fortunes[i].text, "Your %s %s %s %s.", adjectives[adjective_index], verbs[verb_index], nouns[noun_index], adjectives[adjective_index]);
        fortunes[i].length = strlen(fortunes[i].text);
    }
}

void print_fortune(struct fortune fortune) {
    printf("\"%s\"\n", fortune.text);
}