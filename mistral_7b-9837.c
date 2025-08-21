//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to sanitize user input using a custom filter
char* filter(char* input, int len) {
    int i;
    for (i = 0; i < len; i++) {
        if (input[i] < ' ' || input[i] > '~') {
            input[i] = '\0'; // replace non-alphanumeric characters with null character
        }
    }
    return input;
}

int main(int argc, char* argv[]) {
    char user_input[1024];
    char sanitized_input[1024];
    int len;

    printf("\nWelcome to the Sanitarium!\n");
    printf("Where your input is cleansed of all impurities!\n");
    printf("Enter your unsanitized input below:\n");

    fgets(user_input, sizeof(user_input), stdin); // read user input from stdin
    len = strlen(user_input); // get length of user input

    // sanitize user input using custom filter
    filter(user_input, len);

    printf("\nYour sanitized input is:\n");
    printf("%s\n", user_input);

    // check if sanitized input is empty, if so, print error message and exit
    if (strlen(user_input) <= 0) {
        printf("\nError: Empty input detected!\n");
        exit(1);
    }

    // print sanitized input to file "sanitized_output.txt"
    FILE* output_file = fopen("sanitized_output.txt", "w");
    fprintf(output_file, "%s\n", user_input);
    fclose(output_file);

    printf("\nYour sanitized input has been saved to sanitized_output.txt\n");

    // print message confirming successful sanitization
    printf("\nYour input has been successfully sanitized!\n");

    // sleep for 5 seconds before exiting
    sleep(5);

    return 0;
}