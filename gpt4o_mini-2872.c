//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to split a string into two parts
void splitString(const char *input, char *part1, char *part2) {
    int length = strlen(input);
    int mid = length / 2;

    strncpy(part1, input, mid);
    part1[mid] = '\0';  // Null-terminate the first part

    strcpy(part2, input + mid);  // Copy the second part
}

// Function to reverse a string
void reverseString(char *str) {
    int start = 0;
    int end = strlen(str) - 1;
    
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to concatenate two strings
void concatenateStrings(const char *part1, const char *part2, char *result) {
    strcpy(result, part1);
    strcat(result, part2);
}

int main() {
    char input[MAX_SIZE];
    char part1[MAX_SIZE];
    char part2[MAX_SIZE];
    char reversedPart1[MAX_SIZE];
    char reversedPart2[MAX_SIZE];
    char upperPart2[MAX_SIZE];
    char output[MAX_SIZE * 2];

    printf("Enter a string (max %d characters): ", MAX_SIZE - 1);
    fgets(input, MAX_SIZE, stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = '\0';

    // Split the string
    splitString(input, part1, part2);
    
    // Reverse the first part
    strcpy(reversedPart1, part1);
    reverseString(reversedPart1);
    
    // Reverse the second part
    strcpy(reversedPart2, part2);
    reverseString(reversedPart2);
    
    // Convert the second part to uppercase
    strcpy(upperPart2, reversedPart2);
    toUpperCase(upperPart2);
    
    // Concatenate the results
    concatenateStrings(reversedPart1, upperPart2, output);

    // Display the final output
    printf("Input String: %s\n", input);
    printf("Part 1: %s\n", part1);
    printf("Part 2: %s\n", part2);
    printf("Reversed Part 1: %s\n", reversedPart1);
    printf("Reversed Part 2: %s\n", reversedPart2);
    printf("Uppercase Part 2: %s\n", upperPart2);
    printf("Final Output: %s\n", output);

    return 0;
}