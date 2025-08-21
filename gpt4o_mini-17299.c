//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 100

void processLine(char *line);
void toUpperCase(char *str);
void countWords(char *line);
void printWordFrequency(char *line);
void removePunctuation(char *input, char *output);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];

    // Open the text file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    printf("Processing text file...\n\n");

    // Read lines from the file and process each line
    while (fgets(line, sizeof(line), file)) {
        printf("Original Line: %s", line);
        
        // Call function to process the line
        processLine(line);
        printf("\n");
    }
    
    fclose(file);
    printf("Finished processing the file.\n");
    return EXIT_SUCCESS;
}

void processLine(char *line) {
    char cleanLine[MAX_LINE_LENGTH];
    
    // Remove punctuation from line
    removePunctuation(line, cleanLine);
    
    printf("Cleaned Line: %s\n", cleanLine);
    toUpperCase(cleanLine); // Convert to uppercase
    printf("Uppercase Line: %s\n", cleanLine);
    countWords(cleanLine);   // Count words
    printWordFrequency(cleanLine); // Print word frequency
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void countWords(char *line) {
    int wordCount = 0;
    char *token = strtok(line, " \n");
    
    while (token != NULL) {
        wordCount++;
        token = strtok(NULL, " \n");
    }
    
    printf("Total Word Count: %d\n", wordCount);
}

void printWordFrequency(char *line) {
    char *words[MAX_LINE_LENGTH];
    int frequency[MAX_LINE_LENGTH] = {0};
    int wordCount = 0;

    char *token = strtok(line, " \n");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(words[i], token) == 0) {
                frequency[i]++;
                found = 1;
                break;
            }
        }
        
        if (!found) {
            words[wordCount] = strdup(token);
            frequency[wordCount] = 1;
            wordCount++;
        }
        
        token = strtok(NULL, " \n");
    }

    printf("Word Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i], frequency[i]);
        free(words[i]);
    }
}

void removePunctuation(char *input, char *output) {
    int j = 0;

    for (int i = 0; input[i]; i++) {
        if (isalnum((unsigned char)input[i]) || isspace((unsigned char)input[i])) {
            output[j++] = input[i];
        }
    }
    
    output[j] = '\0';
}