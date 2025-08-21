//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize username
void sanitize_username(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isalnum(input[i]) || input[i] == '_') { // Allow alphanumeric and underscore
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Function to sanitize email
void sanitize_email(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isalnum(input[i]) || input[i] == '.' || input[i] == '@' || input[i] == '_') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Function to sanitize input not allow SQL special characters
void sanitize_sql(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '_') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Function to sanitize command input (No special characters allowed)
void sanitize_command(char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '-') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Entry point of the program
int main() {
    char username[MAX_INPUT_LENGTH], email[MAX_INPUT_LENGTH], sql_input[MAX_INPUT_LENGTH], command_input[MAX_INPUT_LENGTH];
    char sanitized_username[MAX_INPUT_LENGTH], sanitized_email[MAX_INPUT_LENGTH], sanitized_sql[MAX_INPUT_LENGTH], sanitized_command[MAX_INPUT_LENGTH];

    printf("Welcome to the Ultimate User Input Sanitizer!\n");
    
    // Capture and sanitize username
    printf("Please enter your username (only letters, numbers, and underscores allowed): ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0; // Strip newline
    sanitize_username(username, sanitized_username);
    printf("Sanitized Username: %s\n", sanitized_username);

    // Capture and sanitize email
    printf("Please enter your email address: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Strip newline
    sanitize_email(email, sanitized_email);
    printf("Sanitized Email: %s\n", sanitized_email);

    // Capture and sanitize SQL input
    printf("Please enter a SQL-like statement (whitelist mode): ");
    fgets(sql_input, sizeof(sql_input), stdin);
    sql_input[strcspn(sql_input, "\n")] = 0; // Strip newline
    sanitize_sql(sql_input, sanitized_sql);
    printf("Sanitized SQL Input: %s\n", sanitized_sql);

    // Capture and sanitize command input
    printf("Please enter a command string: ");
    fgets(command_input, sizeof(command_input), stdin);
    command_input[strcspn(command_input, "\n")] = 0; // Strip newline
    sanitize_command(command_input, sanitized_command);
    printf("Sanitized Command Input: %s\n", sanitized_command);
  
    printf("Thank you for using our sanitizer! Stay safe from unwarranted inputs! 🚀✨\n");
  
    return 0;
}