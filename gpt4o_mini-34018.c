//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to count words in a string
int countWordsInLine(const char *line) {
    int count = 0;
    bool inWord = false;

    for (int i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            inWord = false; // We have hit a space, so we are not in a word
        } else if (!inWord) {
            inWord = true; // We have found a new word
            count++;
        }
    }
    return count;
}

// Main function to read the file and count words
int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int totalWordCount = 0;

    // Opening the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Oh no! I couldn't open the file. Please make sure it exists!\n");
        return 1; // Exit if the file can't be opened
    }

    printf("Hooray! Let's read the file and count the words together!\n");

    // Read each line from the file and count words
    while (fgets(line, sizeof(line), file)) {
        int wordCountInLine = countWordsInLine(line);
        totalWordCount += wordCountInLine;
        printf("Found %d word(s) in this line!\n", wordCountInLine);
    }

    // Closing the file
    fclose(file);

    // Displaying the total count of words
    printf("\nWe did it! We counted a total of %d word(s) in the file!\n", totalWordCount);

    if (totalWordCount == 0) {
        printf("It seems like the file is empty or doesn't contain any words. Let's add some words next time! 😄\n");
    } else {
        printf("What an adventure! Reading and counting made our day! 🎉\n");
    }

    return 0; // Indicating successful completion
}