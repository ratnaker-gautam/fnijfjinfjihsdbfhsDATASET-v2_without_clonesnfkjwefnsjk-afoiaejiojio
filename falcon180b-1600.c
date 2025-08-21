//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* token = strtok(str, " ");

    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    return count;
}

// Function to print the frequency of each word in a string
void printFreq(char* str) {
    char* token = strtok(str, " ");
    int freq[26] = { 0 }; // Assuming only lowercase letters

    while (token!= NULL) {
        freq[(int)token[0] - 97]++; // 97 is the ASCII code for 'a'
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
            printf("%c: %d\n", (char)('a' + i), freq[i]);
        }
    }
}

// Function to analyze the log file and print the results
void analyzeLog(FILE* logFile) {
    char line[1024];
    int lineCount = 0;
    int totalWords = 0;
    int maxWords = 0;
    int minWords = 999;
    int avgWords = 0;

    while (fgets(line, sizeof(line), logFile)!= NULL) {
        lineCount++;
        totalWords += countWords(line);

        if (countWords(line) > maxWords) {
            maxWords = countWords(line);
        }

        if (countWords(line) < minWords) {
            minWords = countWords(line);
        }
    }

    avgWords = totalWords / lineCount;

    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", totalWords);
    printf("Average words per line: %.2f\n", (double)avgWords / lineCount);
    printf("Minimum words per line: %d\n", minWords);
    printf("Maximum words per line: %d\n", maxWords);

    rewind(logFile);
    while (fgets(line, sizeof(line), logFile)!= NULL) {
        printFreq(line);
    }
}

int main() {
    FILE* logFile = fopen("log.txt", "r");

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    analyzeLog(logFile);

    fclose(logFile);
    return 0;
}