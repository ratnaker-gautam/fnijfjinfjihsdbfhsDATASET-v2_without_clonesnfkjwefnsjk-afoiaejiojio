//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int main() {
    FILE* file;
    char line[1000];
    int totalWords = 0;
    int lineCount = 0;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read each line of the file and count the words
    while (fgets(line, sizeof(line), file)!= NULL) {
        totalWords += countWords(line);
        lineCount++;
    }

    // Close input file
    fclose(file);

    // Open output file
    file = fopen("output.txt", "w");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Write the total word count and average words per line to the output file
    fprintf(file, "Total word count: %d\n", totalWords);
    fprintf(file, "Average words per line: %.2f\n", (float)totalWords / lineCount);

    // Close output file
    fclose(file);

    return 0;
}