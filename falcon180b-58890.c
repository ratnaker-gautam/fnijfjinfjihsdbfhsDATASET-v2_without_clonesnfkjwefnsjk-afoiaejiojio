//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to count the number of vowels in a string
int count_vowels(char* str) {
    int count = 0;
    char vowels[] = "aeiouAEIOU";

    for (int i = 0; str[i]!= '\0'; i++) {
        if (strchr(vowels, str[i])!= NULL) {
            count++;
        }
    }

    return count;
}

// Function to remove all vowels from a string
void remove_vowels(char* str) {
    char vowels[] = "aeiouAEIOU";
    int i = 0;

    while (str[i]!= '\0') {
        if (strchr(vowels, str[i]) == NULL) {
            str[i] = str[i + 1];
        } else {
            i++;
        }
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0, j = strlen(str) - 1;

    while (i < j) {
        if (str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}

int main() {
    char str[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character

    // Reverse the string
    reverse_string(str);
    printf("Reversed string: %s\n", str);

    // Count the number of vowels in the string
    int vowel_count = count_vowels(str);
    printf("Number of vowels: %d\n", vowel_count);

    // Remove all vowels from the string
    remove_vowels(str);
    printf("String without vowels: %s\n", str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}