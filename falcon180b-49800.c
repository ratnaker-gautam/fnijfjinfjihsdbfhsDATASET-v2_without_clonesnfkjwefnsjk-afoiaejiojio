//Falcon-180B DATASET v1.0 Category: Error handling ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

int main() {
    char input[MAX_LENGTH];
    int i, j, count;
    char *token;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Count number of words in input
    count = 0;
    token = strtok(input, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    // Allocate memory for array of words
    char **words = malloc(count * sizeof(char*));
    if (words == NULL) {
        printf("Error: Not enough memory.\n");
        exit(1);
    }

    // Copy words into array
    i = 0;
    token = strtok(input, " ");
    while (token!= NULL) {
        words[i] = strdup(token);
        i++;
        token = strtok(NULL, " ");
    }

    // Sort words alphabetically
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (strcmp(words[j], words[i]) < 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words
    printf("Sorted words:\n");
    for (i = 0; i < count; i++) {
        printf("%s\n", words[i]);
    }

    // Free memory
    for (i = 0; i < count; i++) {
        free(words[i]);
    }
    free(words);

    return 0;
}