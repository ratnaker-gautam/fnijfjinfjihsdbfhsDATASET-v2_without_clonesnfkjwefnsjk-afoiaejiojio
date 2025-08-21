//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void countWordsInLine(const char *line, int *wordCount) {
    int inWord = 0; // A flag that tells us if we are in a word or not
    char currentChar; // To hold the current character we are looking at

    // Going character by character to astonish ourselves!
    for (int i = 0; line[i] != '\0'; i++) {
        currentChar = line[i];
        
        // Shocked! Is it an alphabetic character?
        if (isalpha(currentChar)) {
            if (!inWord) {
                inWord = 1;
                (*wordCount)++;
                // Wow! We increased our word count!
            }
        } else {
            if (inWord) {
                inWord = 0; // Whoah! We left the word!
            }
        }
    }
}

int countWordsInFile(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    // Open the file. Hold your breath!
    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Nada! Could not open file %s\n", filename);
        exit(EXIT_FAILURE); // What?! We cannot proceed without the file!
    }

    // Read line by line! It's about to get intense!
    while (fgets(line, sizeof(line), file) != NULL) {
        int wordCountInLine = 0; // Zero words at first! Can you believe it?
        countWordsInLine(line, &wordCountInLine);

        totalWords += wordCountInLine; // How astonishing!
        printf("We counted %d words in this line! What a surprise!\n", wordCountInLine);
    }

    fclose(file); // The end (of the file)!
    return totalWords;
}

int main(int argc, char *argv[]) {
    // What? Did you say you want to count words?
    if (argc != 2) {
        fprintf(stderr, "Eek! Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE; // A shocking failure!
    }

    const char *filename = argv[1];
    int totalWords = countWordsInFile(filename); // Counting it all!

    // Can you believe it??
    printf("In total, we uncovered %d words in the file %s. Amazing, isn't it?\n", totalWords, filename);

    return EXIT_SUCCESS; // We did it! Hooray!
}