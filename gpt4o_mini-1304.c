//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void countWordsInFile(const char *filename);
void displayWordCount(int wordCount);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Hello there! 🌟 To use this Gratitude Word Count Tool, please provide a text file as an argument. 😊\n");
        printf("Example: ./word_count_tool myfile.txt\n");
        return 1;
    }

    countWordsInFile(argv[1]);
    return 0;
}

void countWordsInFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Oh no! We couldn't open the file. Please ensure the file exists and try again. 🙁");
        return;
    }

    int wordCount = 0;
    int inWord = 0; // Track whether we're currently inside a word
    char ch;

    while ((ch = fgetc(file)) != EOF) {
        if (isspace(ch)) {
            if (inWord) {
                inWord = 0; // We just finished a word
            }
        } else {
            if (!inWord) {
                wordCount++; // We've found a new word!
                inWord = 1; // We're now inside a word
            }
        }
    }

    fclose(file);
    displayWordCount(wordCount);
}

void displayWordCount(int wordCount) {
    if (wordCount == 0) {
        printf("The file contains no words. Perhaps it’s a work of art? 🎨\n");
    } else {
        printf("🎉 You have a total of %d wonderful word%s in the file! Thank you for sharing your words! 🙌\n",
               wordCount, (wordCount > 1) ? "s" : "");
    }
}