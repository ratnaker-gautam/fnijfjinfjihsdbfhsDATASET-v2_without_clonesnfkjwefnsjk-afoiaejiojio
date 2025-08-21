//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to remove all whitespace characters from a string
void remove_whitespace(char* str) {
    int i = 0;
    int j = 0;

    while (str[i]) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
        i++;
    }

    str[j] = '\0';
}

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to convert a string to uppercase
void to_uppercase(char* str) {
    int i = 0;

    while (str[i]) {
        str[i] = toupper(str[i]);
        i++;
    }
}

// Function to count the number of vowels in a string
int count_vowels(char* str) {
    int count = 0;
    int i = 0;

    while (str[i]) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            count++;
        }
        i++;
    }

    return count;
}

// Function to replace all occurrences of a substring with another substring
void replace_substring(char* str, char* old_substr, char* new_substr) {
    int i = 0;
    int j = 0;
    int old_len = strlen(old_substr);
    int new_len = strlen(new_substr);
    char temp[MAX_LENGTH];

    while (str[i]) {
        if (strncmp(str + i, old_substr, old_len) == 0) {
            strncpy(temp, str + i, MAX_LENGTH);
            temp[old_len] = '\0';
            strcat(temp, new_substr);
            strcpy(str + i, temp);
            i += new_len - old_len;
        } else {
            str[j++] = str[i++];
        }
    }

    str[j] = '\0';
}

int main() {
    char input_string[MAX_LENGTH];

    // Get input string from user
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);

    // Remove all whitespace characters from the input string
    remove_whitespace(input_string);

    // Reverse the input string
    reverse_string(input_string);

    // Convert the input string to uppercase
    to_uppercase(input_string);

    // Count the number of vowels in the input string
    int vowel_count = count_vowels(input_string);

    // Replace all occurrences of "the" with "THE"
    replace_substring(input_string, "the", "THE");

    // Print the modified string and the vowel count
    printf("Modified string: %s\n", input_string);
    printf("Number of vowels: %d\n", vowel_count);

    return 0;
}