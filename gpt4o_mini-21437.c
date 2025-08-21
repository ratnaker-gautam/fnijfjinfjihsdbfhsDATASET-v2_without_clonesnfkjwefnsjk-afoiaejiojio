//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define BLACKSMITH "Blacksmith"
#define WIZARD "Wizard"
#define NOBLE "Noble"

void welcome_message() {
    printf("Welcome, brave traveler, to the realm of C!\n");
    printf("Here lies the tower of input, where only the pure may enter.\n");
    printf("State thy name and title, lest the shadows take you!\n\n");
}

void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    // Filter each character
    for(int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Allow only letters, spaces, and some acceptable symbols
        if (isalpha(input[i]) || isspace(input[i]) || input[i] == '-') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

void display_title(const char *title) {
    if (strcmp(title, BLACKSMITH) == 0) {
        printf("Oh valued Blacksmith, your hammer strikes true!\n");
    } else if (strcmp(title, WIZARD) == 0) {
        printf("Esteemed Wizard, may your spells weave wonders.\n");
    } else if (strcmp(title, NOBLE) == 0) {
        printf("Noble traveler, your dignity precedes you.\n");
    } else {
        printf("Ah, a commoner! Welcome to our grand domain!\n");
    }
}

int main() {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];
    char title[MAX_INPUT_LENGTH];
    
    welcome_message();

    // Prompt for name
    printf("Enter thy name: ");
    fgets(raw_input, sizeof(raw_input), stdin);
    raw_input[strcspn(raw_input, "\n")] = 0; // Remove trailing newline

    // Sanitize the name
    sanitize_input(raw_input, sanitized_input);
    printf("Thy name hath been recorded as: %s\n\n", sanitized_input);

    // Prompt for title
    printf("State thy title (Blacksmith, Wizard, Noble): ");
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = 0; // Remove trailing newline

    // Sanitize the title
    sanitize_input(title, sanitized_input);
    display_title(sanitized_input);

    // Conclude the interaction
    printf("\nMay thy path be strewn with glory and valor, brave one!\n");
    printf("Now go forth and conquer the quests that await thee!\n");

    return 0;
}