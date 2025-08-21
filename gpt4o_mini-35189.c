//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define SANITIZED_INPUT_SIZE 256

void display_banner() {
    printf("\n");
    printf("  _____            _       ____           _           _   \n");
    printf(" |_   _|          | |     |  _ \\         | |         | |  \n");
    printf("   | |  _ __   __| | ___ | |_) |_ __ __ _| |__   __ _| |_ \n");
    printf("   | | | '_ \\ / _` |/ _ \\|  _ <| '__/ _` | '_ \\ / _` | __|\n");
    printf("  _| |_| | | | (_| | (_) | |_) | | | (_| | |_) | (_| | |_ \n");
    printf(" |_____|_| |_|\\__,_|\\___/|____/|_|  \\__,_|_.__/ \\__,_|\\__|\n");
    printf("\n");
    printf("-------------------------------------------------------------\n");
    printf(" Neon Network Input Sanitizer\n");
    printf(" Guard your data like a cybernetic samurai!\n");
    printf("-------------------------------------------------------------\n\n");
}

void sanitize_input(const char* input, char* sanitized) {
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < SANITIZED_INPUT_SIZE - 1; i++) {
        // Allow only alphanumeric characters, spaces, and some specific symbols
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '_' || input[i] == '-') {
            sanitized[j++] = input[i];
        }
        // Dropping all other characters to prevent injections and attacks
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

void log_input(const char* original, const char* sanitized) {
    FILE* log_file = fopen("sanitization_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Original: '%s'\n", original);
        fprintf(log_file, "Sanitized: '%s'\n\n", sanitized);
        fclose(log_file);
    } else {
        printf("Failed to open log file.\n");
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized[SANITIZED_INPUT_SIZE];

    display_banner();

    while (1) {
        printf(">>> Enter a command (or type 'exit' to quit): ");
        if (fgets(input, sizeof(input), stdin) != NULL) {
            // Remove newline character from input if present
            size_t length = strlen(input);
            if (length > 0 && input[length - 1] == '\n') {
                input[length - 1] = '\0';
            }

            if (strcmp(input, "exit") == 0) {
                printf("Exiting Neon Network... Stay safe, Data Runner!\n");
                break;
            }

            sanitize_input(input, sanitized);
            printf("Sanitized Input: '%s'\n", sanitized);
            log_input(input, sanitized);
        } else {
            printf("Error reading input. Please try again.\n");
        }
    }

    return 0;
}