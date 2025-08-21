//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold our cheerful messages
struct cheerful_message {
    char *message;
    size_t length;
};

// Function to generate a cheerful message
struct cheerful_message generate_cheerful_message(void) {
    // Use srand to generate a random number between 1 and 10
    int random_number = rand() % 10 + 1;

    // Use a switch statement to generate a message based on the random number
    switch (random_number) {
        case 1:
            return (struct cheerful_message) { "YAY!", 4 };
        case 2:
            return (struct cheerful_message) { "WOOHOO!", 5 };
        case 3:
            return (struct cheerful_message) { "PARTY TIME!", 7 };
        case 4:
            return (struct cheerful_message) { "YOU ROCK!", 5 };
        case 5:
            return (struct cheerful_message) { "FANTASTIC!", 7 };
        case 6:
            return (struct cheerful_message) { "KEEP ON GOING!", 8 };
        case 7:
            return (struct cheerful_message) { "JUST DO IT!", 5 };
        case 8:
            return (struct cheerful_message) { "WOOT!", 3 };
        case 9:
            return (struct cheerful_message) { "HURRAY!", 4 };
        case 10:
            return (struct cheerful_message) { "YOU GOT THIS!", 6 };
        default:
            return (struct cheerful_message) { "OOPS!", 3 };
    }
}

int main(void) {
    // Create a cheerful message
    struct cheerful_message message = generate_cheerful_message();

    // Print the message
    printf("%s\n", message.message);

    return 0;
}