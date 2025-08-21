//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to count the number of vowels in a string
int countVowels(const char *str) {
    int count = 0;
    while (*str) {
        char ch = tolower(*str);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
        str++;
    }
    return count;
}

// Function to encode the string by shifting each character by 3 positions
void encodeString(char *str) {
    while (*str) {
        *str = *str + 3;  // Shift character by 3 positions
        str++;
    }
}

// Function to decode the string by shifting each character back by 3 positions
void decodeString(char *str) {
    while (*str) {
        *str = *str - 3;  // Shift character back by 3 positions
        str++;
    }
}

int main() {
    char str[MAX_LENGTH];
    
    printf("Enter a string (max 255 characters): ");
    fgets(str, sizeof(str), stdin);

    // Remove newline character if present
    str[strcspn(str, "\n")] = 0;

    // Reverse the string
    char reversed[MAX_LENGTH];
    strcpy(reversed, str);
    reverseString(reversed);
    printf("Reversed string: %s\n", reversed);

    // Count vowels
    int vowelCount = countVowels(str);
    printf("Number of vowels in the original string: %d\n", vowelCount);

    // Encode the string
    char encoded[MAX_LENGTH];
    strcpy(encoded, str);
    encodeString(encoded);
    printf("Encoded string: %s\n", encoded);

    // Decode the string
    char decoded[MAX_LENGTH];
    strcpy(decoded, encoded);
    decodeString(decoded);
    printf("Decoded string: %s\n", decoded);

    // Display the length of the original string
    printf("Length of the original string: %lu\n", strlen(str));

    // Check if original string is a palindrome
    if (strcmp(str, reversed) == 0) {
        printf("The original string is a palindrome.\n");
    } else {
        printf("The original string is not a palindrome.\n");
    }

    // Display the string in uppercase
    char upper[MAX_LENGTH];
    for (int i = 0; i < strlen(str); i++) {
        upper[i] = toupper(str[i]);
    }
    upper[strlen(str)] = '\0'; // Null terminate the string
    printf("Uppercase version: %s\n", upper);

    // Display each character in the string along with its ASCII value
    printf("Characters and ASCII values:\n");
    for (int i = 0; i < strlen(str); i++) {
        printf("Character: '%c' - ASCII: %d\n", str[i], str[i]);
    }

    return 0;
}