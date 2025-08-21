//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes(struct fortune fortunes[NUM_FORTUNES]) {
    const char* adjectives[] = {"happy", "sad", "exciting", "boring", "funny", "serious", "romantic", "lonely", "successful", "unsuccessful"};
    const char* nouns[] = {"love", "money", "career", "health", "friends", "family", "travel", "education", "adventure", "peace"};
    const char* verbs[] = {"will find", "will lose", "will meet", "will miss", "will gain", "will lose", "will experience", "will discover", "will achieve", "will miss"};

    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        int adjective_index = rand() % 10;
        int noun_index = rand() % 10;
        int verb_index = rand() % 10;

        sprintf(fortunes[i].text, "Your %s %s %s.", adjectives[adjective_index], nouns[noun_index], verbs[verb_index]);
        fortunes[i].length = strlen(fortunes[i].text);
    }
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];

    generate_fortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a fortune:\n");

        for (int i = 0; i < NUM_FORTUNES; i++) {
            printf("%d. %s\n", i + 1, fortunes[i].text);
        }

        printf("0. Exit\n");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= NUM_FORTUNES) {
            printf("Your fortune: %s\n", fortunes[choice - 1].text);
        }

    } while (choice!= 0);

    return 0;
}