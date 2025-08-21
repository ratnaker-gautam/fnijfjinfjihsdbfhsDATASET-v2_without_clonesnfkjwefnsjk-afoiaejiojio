//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

// Fortune structure
typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(Fortune fortune);

int main() {
    Fortune fortunes[NUM_FORTUNES];
    generateFortunes(fortunes);

    int choice;
    do {
        printf("Enter your choice (1-%d): ", NUM_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= NUM_FORTUNES) {
            printFortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}

// Generates random fortunes
void generateFortunes(Fortune fortunes[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
    }

    const char* verbs[] = {"will", "might", "should", "could", "would", "can", "may"};
    const char* nouns[] = {"love", "success", "happiness", "wealth", "health", "wisdom", "friends", "family", "career", "future"};
    const char* articles[] = {"a", "an", "the"};
    const char* prepositions[] = {"in", "on", "at", "with", "for", "to", "from", "by", "into", "through"};

    for (int i = 0; i < NUM_FORTUNES; i++) {
        int verbIndex = rand() % sizeof(verbs) / sizeof(verbs[0]);
        int nounIndex = rand() % sizeof(nouns) / sizeof(nouns[0]);
        int articleIndex = rand() % sizeof(articles) / sizeof(articles[0]);
        int prepositionIndex = rand() % sizeof(prepositions) / sizeof(prepositions[0]);

        sprintf(fortunes[i].text, "%s %s %s %s %s.", articles[articleIndex], nouns[nounIndex], prepositions[prepositionIndex], verbs[verbIndex], nouns[nounIndex]);
    }
}

// Prints a fortune
void printFortune(Fortune fortune) {
    printf("%s\n", fortune.text);
}