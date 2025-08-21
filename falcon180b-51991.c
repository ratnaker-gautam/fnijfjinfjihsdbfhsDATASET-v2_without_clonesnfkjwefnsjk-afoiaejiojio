//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int count = 0;

    // Check if file exists
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    // Open file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Count words in line
        int i = 0;
        while (i < strlen(line)) {
            if (isspace(line[i])) {
                count++;
            } else {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[MAX_WORD_LENGTH - 1] = '\0';
                printf("%s ", word);
            }
            i++;
        }
    }

    // Close file
    fclose(file);

    // Print total word count
    printf("\nTotal words: %d\n", count);

    return 0;
}