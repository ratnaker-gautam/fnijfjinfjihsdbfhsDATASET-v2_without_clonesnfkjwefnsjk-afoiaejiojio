//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Fortune structure
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generateFortune(Fortune *fortune);
void printFortune(const Fortune *fortune);

int main() {
    srand(time(NULL));

    Fortune fortunes[MAX_FORTUNES];

    // Generate fortunes
    for (int i = 0; i < MAX_FORTUNES; i++) {
        generateFortune(&fortunes[i]);
    }

    // Print a random fortune
    int index = rand() % MAX_FORTUNES;
    printFortune(&fortunes[index]);

    return 0;
}

// Generate a random fortune
void generateFortune(Fortune *fortune) {
    const char *adjectives[] = {"happy", "sad", "exciting", "boring", "successful", "unlucky", "romantic", "lonely"};
    const char *nouns[] = {"life", "love", "career", "family", "travel", "health", "wealth", "happiness"};
    const char *verbs[] = {"will be", "may be", "could be", "should be", "might be", "would be"};

    fortune->length = rand() % 3 + 1; // Random length between 1 and 3 words

    for (int i = 0; i < fortune->length; i++) {
        int type = rand() % 3; // Randomly choose adjective, noun or verb

        if (type == 0) {
            strncat(fortune->text, adjectives[rand() % sizeof(adjectives) / sizeof(adjectives[0])], sizeof(fortune->text) - strlen(fortune->text) - 1);
        } else if (type == 1) {
            strncat(fortune->text, nouns[rand() % sizeof(nouns) / sizeof(nouns[0])], sizeof(fortune->text) - strlen(fortune->text) - 1);
        } else {
            strncat(fortune->text, verbs[rand() % sizeof(verbs) / sizeof(verbs[0])], sizeof(fortune->text) - strlen(fortune->text) - 1);
        }

        if (i < fortune->length - 1) {
            strncat(fortune->text, " ", sizeof(fortune->text) - strlen(fortune->text) - 1);
        }
    }

    fortune->text[sizeof(fortune->text) - 1] = '\0'; // Null terminate the string
}

// Print a fortune
void printFortune(const Fortune *fortune) {
    printf("Your fortune: %s\n", fortune->text);
}