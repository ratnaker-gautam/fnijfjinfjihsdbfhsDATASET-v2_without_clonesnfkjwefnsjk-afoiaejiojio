//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 4096

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
           c == ':' || c == '/' || c == '?' || c == '#' || c == '[' || 
           c == ']' || c == '@' || c == '!' || c == '$' || c == '&' || 
           c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' || 
           c == ',' || c == ';' || c == '=';
}

// Function to sanitize a given URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;

    for (int i = 0; i < strlen(input_url) && j < SANITIZED_URL_LENGTH - 1; i++) {
        char current_char = input_url[i];

        if (is_valid_url_char(current_char)) {
            sanitized_url[j++] = current_char;
        } else {
            // Convert invalid characters to their %XX hexadecimal representation
            j += sprintf(&sanitized_url[j], "%%%02X", (unsigned char)current_char);
        }
    }

    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to simulate the main Cyberpunk environment
void cyberpunk_env() {
    printf("=== Welcome to the Cyberpunk URL Sanitization Chamber ===\n");
    printf("** Type in the secret URLs from the neon-lit streets **\n");
    printf(">> Input your URL (Max Length: %d): ", MAX_URL_LENGTH);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Enter the Neo-Tokyo Cyberpunk world
    cyberpunk_env();

    // Get the raw URL input from the user
    fgets(input_url, MAX_URL_LENGTH, stdin);
    input_url[strcspn(input_url, "\n")] = 0; // Remove trailing newline

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);
    
    printf("\n--- Raw URL ---\n");
    printf("%s\n", input_url);
    printf("\n--- Sanitized URL ---\n");
    printf("%s\n", sanitized_url);

    // Check for sanitization result
    if (strcmp(input_url, sanitized_url) != 0) {
        printf("\n** Warning: This URL was sanitized! **\n");
    } else {
        printf("\n** No sanitization needed. URL is clean! **\n");
    }

    // End scene
    printf("\n=== End of Sanitation Chamber ===\n");

    return 0;
}