//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUFFER_SIZE 128
#define TIME_LIMIT 30

void print_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be given a random sentence to type.\n");
    printf("You have %d seconds to type it as quickly and accurately as possible.\n\n", TIME_LIMIT);
}

const char* get_random_sentence() {
    const char *sentences[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of difficulty lies opportunity.",
        "That which does not kill us makes us stronger.",
        "Life is really simple, but we insist on making it complicated.",
        "What we think, we become.",
        "Success is not final, failure is not fatal: It is the courage to continue that counts.",
        "You miss 100% of the shots you don't take."
    };
    return sentences[rand() % (sizeof(sentences) / sizeof(sentences[0]))];
}

void start_typing_test() {
    const char *sentence = get_random_sentence();
    char user_input[BUFFER_SIZE];
    int errors = 0;

    printf("Type the following sentence:\n\n");
    printf("\"%s\"\n\n", sentence);
    printf("Press Enter to start and remember you have %d seconds!\n", TIME_LIMIT);
    getchar();

    time_t start_time = time(NULL);
    printf("Go!\n");

    while (difftime(time(NULL), start_time) < TIME_LIMIT) {
        printf("%s", "Your input: ");
        fflush(stdout);
        fgets(user_input, BUFFER_SIZE, stdin);

        // Strip new line if it exists
        user_input[strcspn(user_input, "\n")] = 0;

        // Update error count
        for (int i = 0; user_input[i] != '\0' || sentence[i] != '\0'; i++) {
            if (user_input[i] != sentence[i]) {
                errors++;
            }
        }

        if (strcmp(user_input, sentence) == 0) {
            break;  // User typed it correctly; exit the loop.
        }
    }

    printf("Time's up! You made %d errors.\n", errors);
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    print_instructions();
    start_typing_test();
    return 0;
}