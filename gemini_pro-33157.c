//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The great detective's magnifying glass for input sanitation
int sanitizeInput(char *input, int maxLength) {
    int i, len;
    char *safeChars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";

    // Remove any characters not in the safe list
    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (strchr(safeChars, input[i]) == NULL) {
            input[i] = ' ';
        }
    }
    
    // Trim leading and trailing whitespace
    while (isspace((unsigned char)*input)) {
        input++;
    }
    len = strlen(input);
    while (len > 0 && isspace((unsigned char)input[len - 1])) {
        input[len - 1] = '\0';
        len--;
    }
    
    // Check for excessive length
    if (strlen(input) > maxLength) {
        return 0;
    }

    // Input appears to be safe
    return 1;
}

int main() {
    char input[100];

    printf("Elementary, my dear Watson. Please enter your input:\n");
    fgets(input, sizeof(input), stdin);

    // Apply the magnifying glass
    if (sanitizeInput(input, 50)) {
        printf("Splendid! Your input is pristine.\n");
        printf("Input after sanitation: %s", input);
    } else {
        printf("My dear fellow, your input contains unsavory characters or is too long.\n");
    }

    return 0;
}