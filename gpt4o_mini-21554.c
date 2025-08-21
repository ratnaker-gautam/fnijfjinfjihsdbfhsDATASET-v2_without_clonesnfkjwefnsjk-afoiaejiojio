//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define BUFFER_SIZE 1024

// Function declarations
void getUserInput(char* inputBuffer);
void sanitizeURL(const char* input, char* sanitized);
int isSafeCharacter(char c);
void printSanitizedURL(const char* sanitized);
void distributeWork(const char* input);

int main() {
    char userInput[BUFFER_SIZE];
    getUserInput(userInput);
    distributeWork(userInput);
    return 0;
}

void getUserInput(char* inputBuffer) {
    printf("Enter a URL: ");
    if (fgets(inputBuffer, BUFFER_SIZE, stdin) != NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = 0; // Remove newline character
    }
}

void distributeWork(const char* input) {
    char sanitizedURL[MAX_URL_LENGTH] = {'\0'};
    sanitizeURL(input, sanitizedURL);
    printSanitizedURL(sanitizedURL);
}

void sanitizeURL(const char* input, char* sanitized) {
    // Iterate through the input URL and copy only safe characters
    int j = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (isSafeCharacter(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized URL
}

int isSafeCharacter(char c) {
    // Function to check if a character is allowed in a URL
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}

void printSanitizedURL(const char* sanitized) {
    if (strlen(sanitized) > 0) {
        printf("Sanitized URL: %s\n", sanitized);
    } else {
        printf("No safe characters in the provided URL.\n");
    }
}