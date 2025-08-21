//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to swap case of a string
void swapCase(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32;
        }
    }
}

// Function to remove duplicates from a string
void removeDuplicates(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        for (int j = i + 1; j < len; j++) {
            if (str[i] == str[j]) {
                str[j] = '\0';
            }
        }
    }
}

// Function to count the number of vowels in a string
int countVowels(char* str) {
    int count = 0;
    for (int i = 0; str[i]!= '\0'; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            count++;
        }
    }
    return count;
}

int main() {
    char str[100];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // remove the trailing newline character

    // Reverse the string
    reverseString(str);
    printf("Reversed string: %s\n", str);

    // Swap the case of the string
    swapCase(str);
    printf("Swapped case string: %s\n", str);

    // Remove duplicates from the string
    removeDuplicates(str);
    printf("String without duplicates: %s\n", str);

    // Count the number of vowels in the string
    int vowelCount = countVowels(str);
    printf("Number of vowels: %d\n", vowelCount);

    return 0;
}