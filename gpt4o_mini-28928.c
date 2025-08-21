//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 256
#define ASCII_RANGE 128

void calculateFrequency(const char *content, int *frequency) {
    for (int i = 0; content[i] != '\0'; i++) {
        if (content[i] >= 0 && content[i] < ASCII_RANGE) {
            frequency[(unsigned char)content[i]]++;
        }
    }
}

void displayFrequency(int *frequency) {
    printf("\nCharacter Frequency:\n");
    for (int i = 0; i < ASCII_RANGE; i++) {
        if (frequency[i] > 0) {
            printf("'%c' : %d\n", i, frequency[i]);
        }
    }
}

void displayLine(char lines[MAX_LINES][MAX_LINE_LENGTH], int index) {
    printf("\nLine %d: %s", index + 1, lines[index]);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <eBook.txt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening the file");
        return 1;
    }

    char lines[MAX_LINES][MAX_LINE_LENGTH];
    int lineCount = 0;
    char content[10000] = {0};  // Buffer to store entire book content.
    int frequency[ASCII_RANGE] = {0}; // Frequency counter for characters.
    int totalChars = 0;

    while (fgets(lines[lineCount], MAX_LINE_LENGTH, file) != NULL && lineCount < MAX_LINES) {
        strcat(content, lines[lineCount]); // Build full content for frequency analysis.
        lineCount++;
    }
    fclose(file);
    
    totalChars = strlen(content);
    calculateFrequency(content, frequency);

    // Interaction loop
    int currentLine = 0;
    char command[10];

    printf("E-Book Reader\n");
    printf("Loaded %d lines from '%s'.\n", lineCount, argv[1]);
    printf("Total characters read: %d\n", totalChars);
    displayFrequency(frequency);

    while (1) {
        printf("\nEnter command (next, prev, exit): ");
        scanf("%s", command);

        if (strcmp(command, "next") == 0) {
            if (currentLine < lineCount) {
                displayLine(lines, currentLine);
                currentLine++;
            } else {
                printf("You are at the end of the book.\n");
            }
        } else if (strcmp(command, "prev") == 0) {
            if (currentLine > 0) {
                currentLine--;
                displayLine(lines, currentLine);
            } else {
                printf("You are at the beginning of the book.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the eBook reader. Thank you for using it!\n");
            break;
        } else {
            printf("Invalid command. Please enter 'next', 'prev', or 'exit'.\n");
        }
    }

    return 0;
}