//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STRING_LENGTH 1024
#define MILLISECONDS_PER_SECOND 1000

int main() {
    srand(time(NULL));

    // Create a random word
    char word[MAX_STRING_LENGTH];
    for (int i = 0; i < MAX_STRING_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Create a random number between 1 and 10
    int number = rand() % 10 + 1;

    // Print the random word and number
    printf("Random word: %s\n", word);
    printf("Random number: %d\n", number);

    // Ask the user for their name
    char user_name[MAX_STRING_LENGTH];
    printf("What is your name? ");
    fgets(user_name, MAX_STRING_LENGTH, stdin);

    // Check if the user's name is valid
    if (strlen(user_name) > 0 && user_name[0] != '\n') {
        // Calculate the number of vowels in the user's name
        int vowels = 0;
        for (int i = 0; i < strlen(user_name); i++) {
            if (user_name[i] == 'a' || user_name[i] == 'e' || user_name[i] == 'i' ||
                    user_name[i] == 'o' || user_name[i] == 'u') {
                vowels++;
            }
        }

        // Print the number of vowels and the user's name
        printf("You have %d vowels in your name.\n", vowels);
        printf("Your name is %s\n", user_name);
    } else {
        printf("Invalid name. Please try again.\n");
    }

    // Calculate the number of seconds since the program started
    clock_t start_time = clock();
    double seconds = (double)(clock() - start_time) / CLOCKS_PER_SEC;

    // Print the number of seconds and the current time
    printf("Program has run for %f seconds.\n", seconds);
    struct tm now;
    char buffer[256];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime_r(&seconds, &now));
    printf("Current time is %s\n", buffer);

    // Generate a random number between 1 and 100
    int random_number = rand() % 100 + 1;

    // Print the random number and the current time
    printf("Random number: %d\n", random_number);
    printf("Current time is %s\n", buffer);

    return 0;
}