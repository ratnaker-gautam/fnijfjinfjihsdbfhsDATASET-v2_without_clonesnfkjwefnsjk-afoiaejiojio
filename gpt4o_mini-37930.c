//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function declarations
int levenshtein_distance(const char* str1, const char* str2, int len1, int len2);
int min(int a, int b, int c);

// Entry point
int main() {
    char str1[100], str2[100];
    
    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = '\0'; // Remove newline character

    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0'; // Remove newline character

    int len1 = strlen(str1);
    int len2 = strlen(str2);

    int distance = levenshtein_distance(str1, str2, len1, len2);
    
    printf("Levenshtein distance between '%s' and '%s' is: %d\n", str1, str2, distance);
   
    return 0;
}

// Function to compute the Levenshtein distance recursively
int levenshtein_distance(const char* str1, const char* str2, int len1, int len2) {
    // Base cases
    if (len1 == 0) return len2; // If str1 is empty, all characters of str2 need to be inserted
    if (len2 == 0) return len1; // If str2 is empty, all characters of str1 need to be removed

    // Check if the last characters are the same
    if (str1[len1 - 1] == str2[len2 - 1]) {
        return levenshtein_distance(str1, str2, len1 - 1, len2 - 1);
    }

    // If the last characters are different, consider all possibilities
    // and find the minimum
    return 1 + min(
        levenshtein_distance(str1, str2, len1, len2 - 1),    // Insert
        levenshtein_distance(str1, str2, len1 - 1, len2),    // Remove
        levenshtein_distance(str1, str2, len1 - 1, len2 - 1) // Replace
    );
}

// Function to get the minimum of three integers
int min(int a, int b, int c) {
    if (a <= b && a <= c) return a;
    if (b <= a && b <= c) return b;
    return c;
}