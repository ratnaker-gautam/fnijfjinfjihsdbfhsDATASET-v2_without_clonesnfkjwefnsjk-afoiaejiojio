//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define MAX_INPUT_LENGTH 128
#define WHITE_SPACE " \t\n\r"

// Cyberpunk neon-inspired syntax highlighting effects
void neon_effect(const char* str) {
    printf("\033[1;36m%s\033[0m", str);
}

void print_header() {
    neon_effect("***************************\n");
    neon_effect("*     Cyberpunk Sanitizer   *\n");
    neon_effect("*  Enter Data with Caution! *\n");
    neon_effect("***************************\n");
}

void clean_input(char* input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int j = 0;

    for (int i = 0; i < strlen(input); ++i) {
        if (isalnum(input[i]) || strchr(WHITE_SPACE, input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized);
}

void get_user_input(char* input) {
    printf("Enter your data (no hacking, please): ");
    if (fgets(input, BUFFER_SIZE, stdin) == NULL) {
        neon_effect("Error: Failed to read input!\n");
        exit(EXIT_FAILURE);
    }
    // Remove trailing newline character
    input[strcspn(input, "\n")] = 0;
}

void display_sanitized_input(const char* input) {
    neon_effect("Sanitized Input: ");
    printf("%s\n", input);
}

int main() {
    char user_input[BUFFER_SIZE];

    print_header();
    
    // Capture raw user input
    get_user_input(user_input);
    
    // Display raw input for double-checking
    neon_effect("Raw Input: ");
    printf("%s\n", user_input);

    // Sanitize input
    clean_input(user_input);
    
    // Display sanitized output
    display_sanitized_input(user_input);

    // Log sanitized input for future reference in the cybernetic database
    FILE *log_file = fopen("sanitizer_log.txt", "a");
    if (!log_file) {
        neon_effect("Error: Could not open log file!\n");
        exit(EXIT_FAILURE);
    }
    
    fprintf(log_file, "User Input: %s\n", user_input);
    fclose(log_file);
    
    neon_effect("Input has been logged and sanitized successfully.\n");
    neon_effect("Remember, trust no one and keep your data clean.\n");
    
    return 0;
}