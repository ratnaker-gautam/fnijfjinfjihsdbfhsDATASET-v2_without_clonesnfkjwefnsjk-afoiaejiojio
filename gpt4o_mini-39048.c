//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape sequence to clear the screen
}

void display_holographic_effect() {
    printf("~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~\n");
    printf("          SYSTEM INITIALIZING...\n");
    printf("~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~\n");
}

char* get_input() {
    static char input[MAX_INPUT];
    printf(">>> Enter your string to analyze in the neon darkness: ");
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
    return input;
}

void preprocess_input(char* str, char* processed) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) {
            processed[j++] = tolower((unsigned char)str[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
}

int is_palindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

void display_result(int result) {
    if (result) {
        printf("** Status: The string is a PALINDROME! Green lights flashing. **\n");
    } else {
        printf("** Status: The string is NOT a palindrome. Red lights blinking. **\n");
    }
}

int main() {
    clear_screen();
    display_holographic_effect();

    char* user_input = get_input();
    char processed_input[MAX_INPUT];

    preprocess_input(user_input, processed_input);

    int palindrome_status = is_palindrome(processed_input);
    display_result(palindrome_status);

    printf("\n~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~\n");
    printf("        SYSTEM SHUTTING DOWN...\n");
    printf("~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~\n");
    
    return 0;
}