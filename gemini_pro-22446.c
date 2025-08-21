//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A bunch of funny constants
#define MAGIC_NUMBER 42
#define NOT_FOUND -1
#define TOO_MANY_ATTEMPTS 100

// A struct to hold a funny joke
typedef struct {
    char *question;
    char *answer;
} Joke;

// An array of funny jokes
Joke jokes[] = {
    { "What do you call a fish with no eyes?", "Fsh!" },
    { "Why did the scarecrow win an award?", "Because he was outstanding in his field!" },
    { "What do you call a boomerang that doesn't come back?", "A stick!" },
    { "Why did the golfer wear two pairs of pants?", "In case he got a hole-in-one!" },
    { "What do you call a lazy kangaroo?", "A pouch potato!" }
};

// A function to generate a random number
int get_random_number(int max) {
    srand(time(NULL));
    return rand() % max;
}

// A function to find a funny joke
Joke *find_funny_joke() {
    int attempts = 0;

    // Keep trying to find a funny joke
    while (attempts < TOO_MANY_ATTEMPTS) {
        // Get a random index
        int index = get_random_number(sizeof(jokes) / sizeof(Joke));

        // Make sure the joke is funny
        if (jokes[index].question != NULL && jokes[index].answer != NULL) {
            return &jokes[index];
        }

        // Increment the number of attempts
        attempts++;
    }

    // No funny joke found
    return NULL;
}

// A function to print a funny joke
void print_funny_joke(Joke *joke) {
    if (joke == NULL) {
        printf("Sorry, no funny joke found.\n");
        return;
    }

    // Print the joke
    printf("Question: %s\n", joke->question);
    printf("Answer: %s\n", joke->answer);
}

// The main function
int main() {
    // Find a funny joke
    Joke *joke = find_funny_joke();

    // Print the funny joke
    print_funny_joke(joke);

    return 0;
}