//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void processFile(const char *filename);
void convertToUpperAndCount(const char *line, int *lineCount, int *wordCount, int *charCount);
void printStats(int lineCount, int wordCount, int charCount);
void welcomeMessage();
void farewellMessage();

int main() {
    welcomeMessage();
 
    char filename[100];
    printf("Enter the name of the file to process: ");
    scanf("%99s", filename);

    processFile(filename);

    farewellMessage();
    
    return 0;
}

void welcomeMessage() {
    printf("🎉 Welcome to the Cheerful Text Processor! 🎉\n");
    printf("Get ready to transform your text and have some fun!\n\n");
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Oops! I couldn't open the file %s. Please check if it exists.\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int lineCount = 0, wordCount = 0, charCount = 0;

    printf("📝 Processing the file: %s\n", filename);
    
    while (fgets(line, sizeof(line), file)) {
        convertToUpperAndCount(line, &lineCount, &wordCount, &charCount);
    }

    fclose(file);

    printStats(lineCount, wordCount, charCount);
    printf("✨ All done processing! Have a great day! ✨\n");
}

void convertToUpperAndCount(const char *line, int *lineCount, int *wordCount, int *charCount) {
    (*lineCount)++;
    
    int inWord = 0;
    for (const char *p = line; *p != '\0'; p++) {
        if (isspace(*p)) {
            if (inWord) {
                (*wordCount)++;
                inWord = 0;
            }
        } else {
            putchar(toupper(*p)); // Convert to uppercase and print it
            (*charCount)++;
            inWord = 1;
        }
    }
    
    // Check if the line ends with a word
    if (inWord) {
        (*wordCount)++;
    }

    putchar('\n'); // Move to next line after finishing this one
}

void printStats(int lineCount, int wordCount, int charCount) {
    printf("\n🌟 Summary of your text processing:\n");
    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", wordCount);
    printf("Total characters: %d\n", charCount);
}

void farewellMessage() {
    printf("\n🎈 Thank you for using our Cheerful Text Processor! 🎈\n");
    printf("Goodbye, and don't forget to make your text cheerful!\n");
}