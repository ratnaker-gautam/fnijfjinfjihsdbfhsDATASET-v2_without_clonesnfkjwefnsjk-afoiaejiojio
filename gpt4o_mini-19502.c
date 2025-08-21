//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 2

void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isprint(input[i]) && !isspace(input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

int is_rejoinder_valid(const char *input) {
    return strlen(input) >= MIN_LENGTH && strlen(input) < MAX_LENGTH;
}

void display_sanitized_output(const char *output) {
    printf("Oh, blessed be! The heart speaks: '%s'\n", output);
}

int main() {
    char raw_input[MAX_LENGTH];
    char sanitized_input[MAX_LENGTH];
    char full_story[2 * MAX_LENGTH];

    printf("Enter the name of your beloved, like fair Juliet:\n");
    
    // Accept user input for the name of Juliet/Romeo
    fgets(raw_input, MAX_LENGTH, stdin);
    
    // Sanitize the input
    sanitize_input(raw_input, sanitized_input);

    printf("Now, sweet Romeo, let us hear your lament:\n");
    fgets(raw_input, MAX_LENGTH, stdin);
    
    // Sanitize and validate lament
    sanitize_input(raw_input, sanitized_input);
    
    if (!is_rejoinder_valid(sanitized_input)) {
        printf("The words must flow like a gentle stream, not too brief, not too long. Try again, dear lover!\n");
        return 1;
    }

    // Combine the inputs into a full story
    snprintf(full_story, sizeof(full_story), "Romantic Words: %s\n Juliet's Praise: %s\n", sanitized_input, sanitized_input);

    // Display the combined sanitized output
    display_sanitized_output(full_story);

    printf("Alas! Was their love but a fleeting echo in the night? \n");
    return 0;
}