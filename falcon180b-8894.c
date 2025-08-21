//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

struct Fortune {
    char text[80];
    int likelihood;
};

void generateFortune(struct Fortune* fortune) {
    char* verbs[] = {"will", "might", "could", "should", "would"};
    char* nouns[] = {"love", "success", "wealth", "happiness", "adventure"};
    char* articles[] = {"the", "a", "an"};
    char* prepositions[] = {"in", "with", "through", "by", "for"};

    sprintf(fortune->text, "Your future %s %s %s %s.",
            articles[rand() % 3],
            nouns[rand() % 5],
            prepositions[rand() % 5],
            verbs[rand() % 5]);

    fortune->likelihood = rand() % 101;
}

int main() {
    srand(time(NULL));

    struct Fortune fortunes[NUM_FORTUNES];

    for (int i = 0; i < NUM_FORTUNES; i++) {
        generateFortune(&fortunes[i]);
    }

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I have %d fortunes to tell.\n", NUM_FORTUNES);

    while (1) {
        printf("\nEnter your choice (0-%d): ", NUM_FORTUNES - 1);
        scanf("%d", &choice);

        if (choice >= 0 && choice < NUM_FORTUNES) {
            printf("\nYour fortune: %s (%.2f%% likelihood)\n",
                    fortunes[choice].text,
                    fortunes[choice].likelihood);
        } else {
            printf("Invalid choice.\n");
        }

        printf("\nDo you want another fortune? (y/n): ");
        char answer;
        scanf(" %c", &answer);

        if (answer!= 'y') {
            break;
        }
    }

    return 0;
}