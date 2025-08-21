//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to perform input sanitization
void sanitize_input(const char* input, char* sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
}

// Function to mimic the narrative as characters
void romeo_and_juliet() {
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two lovers, bound by fate but torn apart,\n");
    printf("First, gentle Romeo, a noble heart,\n");
    printf("To seek input from Juliet, a beauty serene.\n\n");

    char juliet_input[MAX_LENGTH];
    char sanitized_input[MAX_LENGTH];

    printf("Romeo: \"Oh, Juliet! What sweet words dost thou send?\"\n");
    printf("Juliet: \"Please, noble Romeo, tell me thy thoughts in a message: \n");
    printf("(Enter a message, only words and numbers shall be allowed!)\n");

    // Taking input from Juliet
    printf("Juliet, enter thy message: ");
    fgets(juliet_input, sizeof(juliet_input), stdin);
    juliet_input[strcspn(juliet_input, "\n")] = 0; // Remove newline character

    // Romeo takes on the duty of sanitizing the input
    sanitize_input(juliet_input, sanitized_input);

    printf("Romeo: \"Your message, sweet Juliet, is as follows:\n");
    printf("\"%s\"\n", sanitized_input);
    
    if (strcmp(sanitized_input, "") == 0) {
        printf("Alas! What sorrow is this? No words of love remain!\n");
    } else {
        printf("Oh, what pure words doth grace my ears! Such love expressed!\n");
        printf("Now we shall keep this message true, without the blemish of deceit!\n");
    }
    
    printf("Thus, they continued to converse, their words forever intertwined,\n");
    printf("In the realm of love, where chaos can't invade, nor harshness bind!\n");
}

int main() {
    romeo_and_juliet();
    return 0;
}