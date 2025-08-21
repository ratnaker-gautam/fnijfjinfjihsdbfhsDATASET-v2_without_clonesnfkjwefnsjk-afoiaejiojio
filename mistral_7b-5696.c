//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

// Happy Colorful Output Function
void happy_output(const char *msg) {
    printf("\033[1;31m"); // Red background
    printf("\033[1;33m%s\033[0m", msg);
}

// Function to sanitize user input using Memset and Strcpy
void sanitize_input(char *input, int length) {
    memset(input, 0, length);
    strcpy(input, "");

    // Happy processing of user input
    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i])) {
            input[i] = toupper(input[i]); // Convert to uppercase
            happy_output(&input[i]);      // Print each valid character in happy color
        } else {
            happy_output("Invalid character detected! Please enter alphanumeric characters only.\n");
            i = strlen(input);            // Set input pointer to the end, discarding invalid character
            break;
        }
    }
}

int main() {
    int input_length = 50;
    char user_input[input_length];

    happy_output("Welcome to the Happy Sanitizer!\n");
    happy_output("Please enter a happy alphanumeric string below:\n");

    // Request user input and sanitize it using sanitize_input() function
    fgets(user_input, input_length, stdin);
    sanitize_input(user_input, strlen(user_input));

    happy_output("\nYour happy string: ");
    printf("%s\n", user_input);

    return 0;
}