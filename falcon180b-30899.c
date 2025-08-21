//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *data;
    int size;
} String;

int main() {
    String s1, s2;
    s1.data = malloc(MAX_SIZE * sizeof(char));
    s2.data = malloc(MAX_SIZE * sizeof(char));
    if (s1.data == NULL || s2.data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(1);
    }
    s1.size = 0;
    s2.size = 0;

    // Read first string from user
    printf("Enter first string: ");
    fgets(s1.data, MAX_SIZE, stdin);
    s1.size = strlen(s1.data) - 1; // Exclude newline character

    // Read second string from user
    printf("Enter second string: ");
    fgets(s2.data, MAX_SIZE, stdin);
    s2.size = strlen(s2.data) - 1; // Exclude newline character

    // Concatenate strings
    String result;
    result.data = malloc(s1.size + s2.size + 1);
    if (result.data == NULL) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(1);
    }
    strcpy(result.data, s1.data);
    strcat(result.data, s2.data);
    result.size = s1.size + s2.size;

    // Print concatenated string
    printf("Concatenated string: %s\n", result.data);

    // Free memory
    free(s1.data);
    free(s2.data);
    free(result.data);

    return 0;
}