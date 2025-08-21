//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char ch;
    *wordCount = 0;
    *lineCount = 0;
    *charCount = 0;
    int inWord = 0;

    while ((ch = fgetc(file)) != EOF) {
        (*charCount)++; // Count the character
        
        if (ch == '\n') {
            (*lineCount)++; // Count the line
        }

        if (isspace(ch)) {
            inWord = 0; // We are not in a word anymore
        } else {
            if (inWord == 0) {
                (*wordCount)++; // We've found a new word!
                inWord = 1; // Now we're in a word
            }
        }
    }
}

void displayResults(long words, long lines, long chars) {
    printf("\n🏁 Word Count Results 🏁\n");
    printf("=========================\n");
    printf("Total words: %ld\n", words);
    printf("Total lines: %ld\n", lines);
    printf("Total characters: %ld\n", chars);
    printf("=========================\n");
    printf("Thank you for using Word Count Tool! 📚✍️\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Oops! You forgot to specify a file. Usage: ./wordcount <filename>\n");
        return EXIT_FAILURE;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("🚨 Error opening the file");
        return EXIT_FAILURE;
    }
    
    long wordCount, lineCount, charCount;
    
    // Start the counting
    countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
    
    // Close the file after counting
    fclose(file);
    
    // Display the results in a stylish way
    displayResults(wordCount, lineCount, charCount);
    
    return EXIT_SUCCESS;
}