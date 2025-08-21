//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_FORTUNE_LENGTH 100
#define NUM_FORTUNES 100

// Fortune structure
typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

// Function prototypes
void generate_fortunes(Fortune fortunes[]);
void print_fortune(Fortune fortune);
int main() {
    Fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);

    // Print a random fortune
    int index = rand() % NUM_FORTUNES;
    print_fortune(fortunes[index]);

    return 0;
}

// Generate random fortunes
void generate_fortunes(Fortune fortunes[]) {
    const char* adjectives[] = {"happy", "sad", "exciting", "boring", "funny", "serious", "romantic", "scary"};
    const char* nouns[] = {"day", "night", "dream", "future", "love", "life", "journey", "adventure"};
    const char* verbs[] = {"will", "may", "might", "could", "should", "would", "can", "must"};
    const char* articles[] = {"a", "an", "the"};

    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = 0;

        // Add an article
        fortunes[i].text[fortunes[i].length++] = articles[rand() % 3][0];

        // Add an adjective
        fortunes[i].text[fortunes[i].length++] = adjectives[rand() % 8][0];
        fortunes[i].text[fortunes[i].length++] = tolower(fortunes[i].text[fortunes[i].length - 1]);

        // Add a noun
        fortunes[i].text[fortunes[i].length++] = nouns[rand() % 8][0];
        fortunes[i].text[fortunes[i].length++] = tolower(fortunes[i].text[fortunes[i].length - 1]);

        // Add a verb
        fortunes[i].text[fortunes[i].length++] = verbs[rand() % 8][0];
        fortunes[i].text[fortunes[i].length++] = tolower(fortunes[i].text[fortunes[i].length - 1]);

        // Add some punctuation
        fortunes[i].text[fortunes[i].length++] = '.';
    }
}

// Print a fortune
void print_fortune(Fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}