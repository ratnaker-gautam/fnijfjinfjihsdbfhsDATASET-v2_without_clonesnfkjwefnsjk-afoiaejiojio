//GPT-4o-mini DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to compute Levenshtein distance recursively
int levenshtein_distance(const char *s1, const char *s2, int len1, int len2) {
    if (len1 == 0) return len2; // If the first string is empty
    if (len2 == 0) return len1; // If the second string is empty

    // Check if the last characters are the same
    if (s1[len1 - 1] == s2[len2 - 1]) {
        return levenshtein_distance(s1, s2, len1 - 1, len2 - 1);
    }
    
    // Calculate costs for different operations: insert, delete, replace
    int insert_cost = levenshtein_distance(s1, s2, len1, len2 - 1) + 1; // Insert
    int delete_cost = levenshtein_distance(s1, s2, len1 - 1, len2) + 1; // Delete
    int replace_cost = levenshtein_distance(s1, s2, len1 - 1, len2 - 1) + 1; // Replace
    
    // Return the minimum of the three operations
    return (insert_cost < delete_cost ? (insert_cost < replace_cost ? insert_cost : replace_cost) 
                                       : (delete_cost < replace_cost ? delete_cost : replace_cost));
}

// Utility function to read string and ensure it's not too long
void read_string(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        perror("Error reading string");
        exit(EXIT_FAILURE);
    }
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

// Main function to drive the program
int main() {
    char s1[100], s2[100];
    
    printf("Levenshtein Distance Calculator\n");
    printf("Enter the first string (max 99 characters): ");
    read_string(s1, sizeof(s1));
    
    printf("Enter the second string (max 99 characters): ");
    read_string(s2, sizeof(s2));
    
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    
    // Calculate the Levenshtein distance
    int distance = levenshtein_distance(s1, s2, len1, len2);
    
    // Output the result
    printf("The Levenshtein distance between \"%s\" and \"%s\" is: %d\n", s1, s2, distance);
    
    return 0;
}