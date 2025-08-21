//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Structure to hold fortunes
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(Fortune fortune);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    generateFortunes(fortunes);

    int choice;
    printf("Welcome to the Automated Fortune Teller.\n");
    printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);
    scanf("%d", &choice);

    if (choice >= 1 && choice <= MAX_FORTUNES) {
        printFortune(fortunes[choice - 1]);
    } else {
        printf("Invalid choice. Please try again.\n");
    }

    return 0;
}

// Generate random fortunes and store them in an array
void generateFortunes(Fortune fortunes[]) {
    const char* adjectives[] = {"mysterious", "enigmatic", "cryptic", "puzzling", "intriguing", "curious", "baffling", "perplexing"};
    const char* nouns[] = {"case", "mystery", "puzzle", "riddle", "secret", "clue", "hint", "message"};
    const char* verbs[] = {"awaits", "beckons", "challenges", "demands", "entices", "calls", "urges", "invites"};

    srand(time(NULL));

    for (int i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = sprintf(fortunes[i].text, "A %s %s %s you.", adjectives[rand() % sizeof(adjectives) / sizeof(char*)], nouns[rand() % sizeof(nouns) / sizeof(char*)], verbs[rand() % sizeof(verbs) / sizeof(char*)]);
    }
}

// Print a fortune
void printFortune(Fortune fortune) {
    printf("%s\n", fortune.text);
}