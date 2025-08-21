//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

char* romanticSanitize(char* input) {
    char* sanitized = (char*)malloc(MAX_INPUT_LENGTH * sizeof(char));
    if (sanitized == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    int j = 0; // Index for sanitized string
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH - 1; i++) {
        char ch = input[i];

        // Check for forbidden characters and smileys that could ruin the romance
        if (isalnum(ch) || isspace(ch) || ch == '.' || ch == ',' || ch == '?' || ch == '!') {
            sanitized[j++] = ch; // Fill sanitized input
        } else if (ch == '<') {
            sanitized[j++] = '&';
            sanitized[j++] = 'l';
            sanitized[j++] = 't';
            sanitized[j++] = ';';
        } else if (ch == '>') {
            sanitized[j++] = '&';
            sanitized[j++] = 'g';
            sanitized[j++] = 't';
            sanitized[j++] = ';';
        } else if (ch == '&') {
            sanitized[j++] = '&';
            sanitized[j++] = 'a';
            sanitized[j++] = 'm';
            sanitized[j++] = 'p';
            sanitized[j++] = ';';
        } 
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    return sanitized;
}

void expressLove(char* sanitizedInput) {
    printf("\nDearest Heart,\n");
    printf("Your words have been heard. You said: \"%s\"\n", sanitizedInput);
    printf("Like a soft breeze on a summer daisy's petal, your message is cherished.\n");
    printf("May our souls dance together through the luminous night;\n");
    printf("Forever entwined, like stars in a passionate embrace...\n\n");
}

void romanticInputSanitizer() {
    char input[MAX_INPUT_LENGTH];
    
    printf("Enter your heartfelt message (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character read by fgets
        input[strcspn(input, "\n")] = '\0';
        
        char* sanitized = romanticSanitize(input);
        expressLove(sanitized);
        
        free(sanitized);
    } else {
        fprintf(stderr, "Input error!\n");
    }
}

int main() {
    printf("Welcome to the Romantic Input Sanitizer\n");
    printf("Let your words flow like a sonnet of love...\n\n");
    
    romanticInputSanitizer();
    
    printf("Thank you for sharing your beautiful thoughts!\n");
    return 0;
}