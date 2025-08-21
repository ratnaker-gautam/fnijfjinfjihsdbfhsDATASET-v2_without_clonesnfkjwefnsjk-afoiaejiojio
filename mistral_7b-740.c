//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STRING_LENGTH 100
#define MIN_STRING_LENGTH 5

void input_string(char *string) {
    printf("Enter a string: ");
    fgets(string, MAX_STRING_LENGTH, stdin);
    string[strcspn(string, "\n")] = '\0';
}

void check_input_string(char *string) {
    if (string == NULL) {
        printf("Error: String pointer is NULL.\n");
        exit(EXIT_FAILURE);
    }

    int length = strlen(string);

    if (length < MIN_STRING_LENGTH) {
        printf("Error: Input string is too short. Minimum length is %d.\n", MIN_STRING_LENGTH);
        exit(EXIT_FAILURE);
    }
}

void manipulate_string(char *string) {
    check_input_string(string);

    char input[MIN_STRING_LENGTH];
    char target[MIN_STRING_LENGTH];
    char *source;

    printf("Input a substring to search for: ");
    fgets(input, MIN_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    printf("Input the target substring to replace it with: ");
    fgets(target, MIN_STRING_LENGTH, stdin);
    target[strcspn(target, "\n")] = '\0';

    int input_length = strlen(input);
    int target_length = strlen(target);

    source = strchr(string, input[0]);

    if (source == NULL) {
        printf("Error: Substring not found in input string.\n");
        return;
    }

    int start_index = source - string;

    int end_index = start_index + input_length;

    if (end_index > MAX_STRING_LENGTH - target_length) {
        printf("Error: Target substring is too long to replace the input substring.\n");
        return;
    }

    memmove(source, target, target_length + 1);

    printf("String manipulation complete!\n");
    printf("Manipulated string: %s\n", string);
}

int main() {
    char input_string[MAX_STRING_LENGTH];

    input_string[0] = '\0';
    manipulate_string(input_string);

    return EXIT_SUCCESS;
}