//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

struct fortune {
    char text[MAX_LENGTH];
    int length;
};

void generate_fortune(struct fortune *fortune) {
    char *adjectives[] = {"happy", "sad", "exciting", "boring", "challenging", "rewarding", "difficult", "easy", "fun", "frustrating"};
    char *nouns[] = {"day", "week", "month", "year", "project", "task", "relationship", "experience", "adventure", "journey"};
    char *verbs[] = {"will be", "has been", "is", "was", "may", "could", "should", "might", "would", "can"};

    srand(time(NULL));
    int rand_index = rand() % 10;

    strncpy(fortune->text, adjectives[rand_index], MAX_LENGTH);
    fortune->length = strlen(fortune->text);

    rand_index = rand() % 10;
    strncat(fortune->text, " ", MAX_LENGTH - fortune->length);
    strncat(fortune->text, nouns[rand_index], MAX_LENGTH - fortune->length);

    rand_index = rand() % 10;
    strncat(fortune->text, " ", MAX_LENGTH - fortune->length);
    strncat(fortune->text, verbs[rand_index], MAX_LENGTH - fortune->length);
}

int main() {
    struct fortune fortune;
    int choice;

    srand(time(NULL));

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will generate a random fortune for you.\n");
    printf("Press any key to continue...\n");
    getchar();

    generate_fortune(&fortune);

    printf("\nYour fortune is: %s\n", fortune.text);

    printf("\nWould you like to hear another fortune? (y/n) ");
    scanf("%s", &choice);

    while (choice == 'y' || choice == 'Y') {
        generate_fortune(&fortune);
        printf("\nYour new fortune is: %s\n", fortune.text);
        printf("\nWould you like to hear another fortune? (y/n) ");
        scanf("%s", &choice);
    }

    return 0;
}