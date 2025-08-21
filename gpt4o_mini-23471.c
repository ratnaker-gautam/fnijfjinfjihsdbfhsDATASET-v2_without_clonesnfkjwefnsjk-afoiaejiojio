//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void to_uppercase(char *str);
int calculate_length(const char *str);
void count_character_frequency(const char *str, int freq[256]);
void display_character_frequency(const int freq[256]);
int is_palindrome(const char *str);

int main() {
    char input[MAX_LENGTH];
    
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    // Remove newline character caused by fgets
    input[strcspn(input, "\n")] = 0;
    
    // Display original string and its length
    printf("Original String: %s\n", input);
    printf("Length of String: %d\n", calculate_length(input));
    
    // Convert the string to uppercase
    char upper_str[MAX_LENGTH];
    strcpy(upper_str, input);
    to_uppercase(upper_str);
    printf("Uppercase String: %s\n", upper_str);
    
    // Count character frequency
    int frequency[256] = {0};
    count_character_frequency(input, frequency);
    display_character_frequency(frequency);
    
    // Check if the string is a palindrome
    if (is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    
    return 0;
}

void to_uppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

int calculate_length(const char *str) {
    return strlen(str);
}

void count_character_frequency(const char *str, int freq[256]) {
    while (*str) {
        freq[(unsigned char)(*str)]++;
        str++;
    }
}

void display_character_frequency(const int freq[256]) {
    printf("\nCharacter Frequency:\n");
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            printf("Character '%c': %d\n", (char)i, freq[i]);
        }
    }
}

int is_palindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;
    while (left < right) {
        if (tolower(str[left]) != tolower(str[right])) {
            return 0;
        }
        left++;
        right--;
    }
    return 1;
}