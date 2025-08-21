//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: recursive
#include <stdio.h>
#include <string.h>

// Function to calculate the minimum of three integers
int min(int a, int b, int c) {
    if (a <= b && a <= c) return a;
    if (b <= a && b <= c) return b;
    return c;
}

// Recursive function to calculate Levenshtein Distance
int levenshtein_recursive(const char *str1, const char *str2, int len1, int len2) {
    // Base case: If one string is empty
    if (len1 == 0) return len2;
    if (len2 == 0) return len1;

    // If the last characters are the same, ignore them and recurse for the remaining substring
    if (str1[len1 - 1] == str2[len2 - 1]) {
        return levenshtein_recursive(str1, str2, len1 - 1, len2 - 1);
    }

    // If the last character is different, compute the count considering all possibilities
    return 1 + min(levenshtein_recursive(str1, str2, len1 - 1, len2),    // Deletion
                   levenshtein_recursive(str1, str2, len1, len2 - 1),    // Insertion
                   levenshtein_recursive(str1, str2, len1 - 1, len2 - 1) // Replacement
                   );
}

// Function to wrap the recursive call and handle lengths
int levenshtein(const char *str1, const char *str2) {
    return levenshtein_recursive(str1, str2, strlen(str1), strlen(str2));
}

// Main function to test the Levenshtein Distance calculator
int main() {
    char str1[100], str2[100];

    printf("Levenshtein Distance Calculator\n");
    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove trailing newline

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove trailing newline

    int distance = levenshtein(str1, str2);
    printf("Levenshtein Distance between \"%s\" and \"%s\" is: %d\n", str1, str2, distance);

    return 0;
}