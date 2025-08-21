//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE_LENGTH 3

// Function prototypes
void sanitizeName(char *name);
int sanitizeAge(const char *ageStr);

// Function to sanitize the user's name
void sanitizeName(char *name) {
    char sanitized[MAX_NAME_LENGTH];
    int j = 0;

    // Iterate through each character in the input name
    for (int i = 0; name[i] != '\0' && j < MAX_NAME_LENGTH - 1; i++) {
        if (isalpha(name[i]) || isspace(name[i])) { 
            // Include only letters and spaces
            sanitized[j++] = name[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string

    // Copy sanitized data back into the original name variable
    strncpy(name, sanitized, MAX_NAME_LENGTH);
    name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
}

// Function to sanitize the user's age
int sanitizeAge(const char *ageStr) {
    int age = 0;
    char *endptr;

    // Convert age string to an integer, checking for conversion errors
    age = strtol(ageStr, &endptr, 10);

    // Return -1 for invalid input, otherwise return the age
    if (endptr == ageStr || *endptr != '\0' || age < 0 || age > 120) {
        return -1;
    }

    return age;
}

int main() {
    char name[MAX_NAME_LENGTH];
    char ageInput[MAX_AGE_LENGTH];
    int age;

    // Prompt user for their name
    printf("Enter your name (only letters and spaces are allowed): ");
    // Use fgets to avoid buffer overflow
    if (fgets(name, sizeof(name), stdin) != NULL) {
        // Remove newline character at the end, if present
        name[strcspn(name, "\n")] = '\0';
    }
    
    // Sanitize the name input
    sanitizeName(name);
    
    // Prompt user for their age
    printf("Enter your age (a number between 0 and 120): ");
    if (fgets(ageInput, sizeof(ageInput), stdin) != NULL) {
        // Remove newline character at the end, if present
        ageInput[strcspn(ageInput, "\n")] = '\0';
    }

    // Sanitize the age input
    age = sanitizeAge(ageInput);
    
    // Check age validity and output results
    if (age == -1) {
        printf("Invalid age entered. Please enter a number between 0 and 120.\n");
    } else {
        printf("Hello %s! You are %d years old.\n", name, age);
    }
    
    return 0;
}