//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove all vowels from a string
void removeVowels(char* str) {
    int i = 0, j = 0;
    char vowels[] = "aeiouAEIOU";
    while (str[i]) {
        if (strchr(vowels, str[i]) == NULL) {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverseString(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
}

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to convert a string to uppercase
void toUpperCase(char* str) {
    int i = 0;
    while (str[i]) {
        str[i] = toupper(str[i]);
        i++;
    }
}

int main() {
    char str1[100] = "The quick brown fox jumps over the lazy dog";
    char str2[100] = "Hello, World!";
    char str3[100] = "Lorem ipsum dolor sit amet, consectetur adipiscing elit";

    // Remove vowels from str1
    removeVowels(str1);
    printf("str1 after removing vowels: %s\n", str1);

    // Reverse str2
    reverseString(str2);
    printf("str2 after reversing: %s\n", str2);

    // Count the number of words in str3
    int count = countWords(str3);
    printf("Number of words in str3: %d\n", count);

    // Convert str1 to uppercase
    toUpperCase(str1);
    printf("str1 after converting to uppercase: %s\n", str1);

    return 0;
}