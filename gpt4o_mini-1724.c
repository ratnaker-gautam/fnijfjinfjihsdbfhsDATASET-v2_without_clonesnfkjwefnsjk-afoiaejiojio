//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LEN 100

// Function declarations
bool is_palindrome(char str[MAX_LEN]);
void convert_to_lowercase(char str[MAX_LEN]);
void strip_non_alphanumeric(char str[MAX_LEN]);
void draw_welcome_art();

int main() {
    draw_welcome_art();
    
    char twinkling_string[MAX_LEN];

    printf("\n🌀 Enter a string of shimmering wonders: ");
    fgets(twinkling_string, MAX_LEN, stdin);

    // Strip away the non-alphanumeric characters and convert to lower case
    strip_non_alphanumeric(twinkling_string);
    convert_to_lowercase(twinkling_string);

    // Check if it is palindrome
    if (is_palindrome(twinkling_string)) {
        printf("✨ Eureka! Your string is a palindrome! ✨\n");
    } else {
        printf("💔 Alas! Your string is not a palindrome! 💔\n");
    }

    return 0;
}

// Function to check if the given string is a palindrome
bool is_palindrome(char str[MAX_LEN]) {
    int length = strlen(str);
    
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return false; // Not a palindrome
        }
    }
    return true; // Is a palindrome
}

// Function to convert string to lowercase
void convert_to_lowercase(char str[MAX_LEN]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to strip non-alphanumeric characters from the string
void strip_non_alphanumeric(char str[MAX_LEN]) {
    char clean_str[MAX_LEN];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) {
            clean_str[j++] = str[i];
        }
    }
    clean_str[j] = '\0'; // Null terminate the clean string
    strcpy(str, clean_str);
}

// Function to draw a welcome ASCII art
void draw_welcome_art() {
    printf("🌌 Welcome to the Palindrome Checker Machine! 🌌\n");
    printf("📜 Your journey into the realm of reflective strings begins! 📜\n");
    printf(" ────────────────────────────── \n");
    printf("       .--.      .--. \n");
    printf("      |o_o |    |o_o | \n");
    printf("      |:_/ |    |:_/ | \n");
    printf("     //   \ \\  //   \ \\ \n");
    printf("    (|     | |  |     |) \n");
    printf("   /'\\_   _/  \\_   _/`\\ \n");
    printf("   \\___)=(___/  \\___)=(___/ \n");
    printf(" ────────────────────────────── \n\n");
}