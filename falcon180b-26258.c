//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char line[MAX_LINE_LENGTH];
    int numWords;
    WordFrequency words[MAX_NUM_LINES];
} LineData;

int main() {
    FILE* file;
    char filename[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    int numLines = 0;
    LineData lineData[MAX_NUM_LINES];

    printf("Enter the name of the file to read: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (numLines >= MAX_NUM_LINES) {
            printf("Error: Too many lines.\n");
            fclose(file);
            return 1;
        }
        numLines++;
        int i = 0;
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (i >= MAX_NUM_LINES) {
                printf("Error: Too many words.\n");
                fclose(file);
                return 1;
            }
            strcpy(lineData[numLines-1].words[i].word, word);
            lineData[numLines-1].words[i].frequency++;
            i++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Enter the word to search for: ");
    scanf("%s", line);

    int found = 0;
    for (int i = 0; i < numLines; i++) {
        for (int j = 0; j < lineData[i].numWords; j++) {
            if (strcmp(lineData[i].words[j].word, line) == 0) {
                printf("Found %s in line %d.\n", line, i+1);
                printf("Frequency: %d\n", lineData[i].words[j].frequency);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("Word not found.\n");
    }

    return 0;
}