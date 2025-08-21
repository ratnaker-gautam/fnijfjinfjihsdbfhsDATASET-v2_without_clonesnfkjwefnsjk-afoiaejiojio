//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256

// Function to apply Shannon's entropy to a string and calculate its diversity
double calculate_entropy(char *str) {
    int frequency[256] = {0};  // Frequency array for ASCII characters
    double entropy = 0.0;
    int length = strlen(str);

    for (int i = 0; i < length; i++) {
        frequency[(unsigned char)str[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            double p = (double)frequency[i] / length; // probability of character
            entropy += -p * log2(p); // Shannon entropy formula
        }
    }

    return entropy;
}

// Function to reverse a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to convert a string to uppercase
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

// Function to count vowels and consonants
void count_vowels_consonants(char *str, int *vowel_count, int *consonant_count) {
    *vowel_count = 0;
    *consonant_count = 0;
    
    for (int i = 0; str[i]; i++) {
        char lower = (char)tolower((unsigned char)str[i]);
        if (lower >= 'a' && lower <= 'z') {
            if (strchr("aeiou", lower)) {
                (*vowel_count)++;
            } else {
                (*consonant_count)++;
            }
        }
    }
}

// Function to concatenate two strings
void concatenate_strings(char *result, char *str1, char *str2) {
    strcpy(result, str1);
    strcat(result, str2);
}

// Function to demonstrate various string manipulations
void demonstrate_string_manipulations() {
    char str1[MAX_STRING_LENGTH], str2[MAX_STRING_LENGTH];
    char concatenated[MAX_STRING_LENGTH * 2];
    char reversed[MAX_STRING_LENGTH];
    
    // Input strings
    printf("Enter the first string: ");
    fgets(str1, MAX_STRING_LENGTH, stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove newline character

    printf("Enter the second string: ");
    fgets(str2, MAX_STRING_LENGTH, stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove newline character

    // Calculate and display entropy
    double entropy1 = calculate_entropy(str1);
    double entropy2 = calculate_entropy(str2);
    printf("Entropy of the first string: %.4f\n", entropy1);
    printf("Entropy of the second string: %.4f\n", entropy2);

    // Reverse the first string
    strcpy(reversed, str1);
    reverse_string(reversed);
    printf("Reversed first string: %s\n", reversed);

    // Convert the second string to uppercase
    to_uppercase(str2);
    printf("Uppercase second string: %s\n", str2);

    // Count vowels and consonants in the first string
    int vowels, consonants;
    count_vowels_consonants(str1, &vowels, &consonants);
    printf("First string has %d vowels and %d consonants.\n", vowels, consonants);

    // Concatenate the strings
    concatenate_strings(concatenated, str1, str2);
    printf("Concatenated string: %s\n", concatenated);
}

// Main function to run the program
int main() {
    demonstrate_string_manipulations();
    return 0;
}