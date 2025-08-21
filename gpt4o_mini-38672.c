//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void toLowerCase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

void removeSpaces(char *src, char *dest) {
    while (*src) {
        if (!isspace(*src)) {
            *dest++ = *src;
        }
        src++;
    }
    *dest = '\0';  // Null-terminate the destination string
}

int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // Is a palindrome
}

void happyGreeting() {
    printf("🎉🎉 Welcome to the Happy Palindrome Checker! 🎉🎉\n");
    printf("🕊️ Let's find out if your string is a palindrome! 🕊️\n");
}

int main() {
    happyGreeting();
    
    char original[MAX_LEN];
    char cleaned[MAX_LEN];

    printf("🌟 Please enter a string (max %d characters):\n", MAX_LEN-1);
    fgets(original, MAX_LEN, stdin);

    // Remove the newline character from fgets
    original[strcspn(original, "\n")] = '\0';

    toLowerCase(original);
    removeSpaces(original, cleaned);

    printf("\n🎈 Cleaned string (spaces removed and lowercased): \"%s\"\n", cleaned);

    if (isPalindrome(cleaned)) {
        printf("🎊 Hooray! The string is a palindrome! 🎊\n");
    } else {
        printf("🚫 Oh no! The string is not a palindrome. 🚫\n");
    }

    printf("\n💖 Thank you for using the Happy Palindrome Checker! 💖\n");
    return 0;
}