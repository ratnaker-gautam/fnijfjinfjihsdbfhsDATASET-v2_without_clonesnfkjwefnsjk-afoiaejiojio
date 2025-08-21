//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

// Struct to hold a fortune
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generateFortune(Fortune* fortune);
void printFortune(const Fortune* fortune);

int main() {
    srand(time(NULL));

    // Array to hold fortunes
    Fortune fortunes[NUM_FORTUNES];

    // Generate fortunes
    for (int i = 0; i < NUM_FORTUNES; ++i) {
        generateFortune(&fortunes[i]);
    }

    // Print a random fortune
    int index = rand() % NUM_FORTUNES;
    printFortune(&fortunes[index]);

    return 0;
}

void generateFortune(Fortune* fortune) {
    const char* nouns[] = {"love", "wealth", "health", "success", "happiness", "peace", "friendship", "adventure", "knowledge", "creativity"};
    const char* verbs[] = {"will come your way", "is in your future", "awaits you", "is just around the corner", "will be yours", "is within reach", "is on the horizon", "awaits you soon", "is in the cards for you", "is yours for the taking"};
    const char* articles[] = {"a", "an", "the"};

    fortune->length = rand() % 3 + 1; // Random length between 1 and 3 words

    if (fortune->length == 1) {
        strcpy(fortune->text, articles[rand() % 3]);
        strcat(fortune->text, " ");
        strcat(fortune->text, nouns[rand() % 10]);
        strcat(fortune->text, " ");
        strcat(fortune->text, verbs[rand() % 10]);
    } else if (fortune->length == 2) {
        strcpy(fortune->text, articles[rand() % 3]);
        strcat(fortune->text, " ");
        strcat(fortune->text, nouns[rand() % 10]);
        strcat(fortune->text, " ");
        strcat(fortune->text, verbs[rand() % 10]);
        strcat(fortune->text, " ");
        strcat(fortune->text, articles[rand() % 3]);
        strcat(fortune->text, " ");
        strcat(fortune->text, nouns[rand() % 10]);
    } else {
        strcpy(fortune->text, articles[rand() % 3]);
        strcat(fortune->text, " ");
        strcat(fortune->text, nouns[rand() % 10]);
        strcat(fortune->text, ", ");
        strcat(fortune->text, verbs[rand() % 10]);
        strcat(fortune->text, ", and ");
        strcat(fortune->text, articles[rand() % 3]);
        strcat(fortune->text, " ");
        strcat(fortune->text, nouns[rand() % 10]);
    }

    fortune->text[fortune->length] = '\0'; // Null terminate the string
}

void printFortune(const Fortune* fortune) {
    printf("Your fortune: %s\n", fortune->text);
}