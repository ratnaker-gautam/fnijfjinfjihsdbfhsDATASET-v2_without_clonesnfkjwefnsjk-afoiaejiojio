//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR_LEN 100
#define ALPHABET_SIZE 26

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to count frequency of characters in a string
void character_frequency(const char *str, int freq[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        freq[i] = 0; // initialize all frequencies to zero
    }
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            freq[tolower(str[i]) - 'a']++;
        }
    }
}

// Function to print the character frequency
void print_frequency(int freq[ALPHABET_SIZE]) {
    printf("Character Frequency:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            printf("%c: %d\n", 'a' + i, freq[i]);
        }
    }
}

// Function to perform a simple encryption (Caesar cipher)
void encrypt_string(char *str, int shift) {
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            char base = islower(str[i]) ? 'a' : 'A';
            str[i] = (str[i] - base + shift) % ALPHABET_SIZE + base;
        }
    }
}

// Function to perform a simple decryption (Caesar cipher)
void decrypt_string(char *str, int shift) {
    encrypt_string(str, ALPHABET_SIZE - shift); // decrypt by reversing the shift
}

int main() {
    char input[MAX_STR_LEN];
    int freq[ALPHABET_SIZE];
    
    printf("Enter a string (max %d characters): ", MAX_STR_LEN - 1);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove trailing newline

    printf("Original String: %s\n", input);
    
    to_lowercase(input);
    reverse_string(input);
    printf("Reversed String: %s\n", input);
    
    character_frequency(input, freq);
    print_frequency(freq);
    
    // Encrypt the string
    int shift;
    printf("Enter shift value for encryption (1-25): ");
    scanf("%d", &shift);

    if (shift < 1 || shift > 25) {
        printf("Invalid shift value! Please enter a value between 1 and 25.\n");
        return 1;
    }

    char encrypted[MAX_STR_LEN];
    strcpy(encrypted, input);
    encrypt_string(encrypted, shift);
    printf("Encrypted String: %s\n", encrypted);

    // Decrypt the string
    char decrypted[MAX_STR_LEN];
    strcpy(decrypted, encrypted);
    decrypt_string(decrypted, shift);
    printf("Decrypted String: %s\n", decrypted);

    // Additional manipulation: Duplicate the string and concatenate
    char concatenated[MAX_STR_LEN * 2];
    snprintf(concatenated, sizeof(concatenated), "%s%s", input, input);
    printf("Concatenated String: %s\n", concatenated);

    // Find the length of the concatenated string
    printf("Length of Concatenated String: %zu\n", strlen(concatenated));

    // Segment the concatenated string into segments of three characters
    printf("Segments of Concatenated String:\n");
    for (int i = 0; i < strlen(concatenated); i += 3) {
        char segment[4] = {0}; // 3 characters + 1 for the null terminator
        strncpy(segment, concatenated + i, 3);
        printf("%s\n", segment);
    }

    return 0;
}