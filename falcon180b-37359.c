//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

// Function prototypes
void generate_fortunes(char fortunes[][80]);
void print_fortune(char fortune[]);

int main() {
    char fortunes[NUM_FORTUNES][80];
    generate_fortunes(fortunes);

    int choice;
    do {
        printf("Enter your choice (1-%d): ", NUM_FORTUNES);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }

        printf("Press enter to continue...\n");
        getchar();
    } while (1);

    return 0;
}

void generate_fortunes(char fortunes[][80]) {
    const char *const adjectives[] = {"miserable", "unlucky", "happy", "fortunate", "successful", "prosperous", "joyful", "peaceful", "calm", "exciting"};
    const char *const nouns[] = {"life", "future", "journey", "path", "destiny", "career", "love", "relationships", "health", "wealth"};
    const char *const verbs[] = {"will be", "is going to be", "might be", "could be", "should be", "would be", "can be", "may be", "must be", "shall be"};

    srand(time(0));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        int adjective_index = rand() % 10;
        int noun_index = rand() % 10;
        int verb_index = rand() % 10;

        sprintf(fortunes[i], "%s %s %s %s.", adjectives[adjective_index], nouns[noun_index], verbs[verb_index], adjectives[adjective_index]);
    }
}

void print_fortune(char fortune[]) {
    printf("%s\n", fortune);
}