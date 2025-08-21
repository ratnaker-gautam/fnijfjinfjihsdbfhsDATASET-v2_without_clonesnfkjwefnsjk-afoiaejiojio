//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 256
#define MAX_LOG_LINES 1000

// Function to recursively read log lines from a file
void readLogLines(FILE *file, char logLines[][MAX_LOG_LINE_LENGTH], int *lineCount) {
    char buffer[MAX_LOG_LINE_LENGTH];
    if (fgets(buffer, MAX_LOG_LINE_LENGTH, file) != NULL) {
        strcpy(logLines[*lineCount], buffer);
        (*lineCount)++;
        readLogLines(file, logLines, lineCount);
    }
}

// Function to recursively analyze the log lines and count occurrences of a keyword
int analyzeLogLines(char logLines[][MAX_LOG_LINE_LENGTH], int lineCount, const char *keyword, int index) {
    if (index >= lineCount) {
        return 0;  // Base case: no more lines to analyze
    }
    int count = 0;
    if (strstr(logLines[index], keyword) != NULL) {
        count = 1;  // Keyword found in this line
    }
    // Recursive call to analyze the next line
    return count + analyzeLogLines(logLines, lineCount, keyword, index + 1);
}

// Function to recursively print log lines with a specified keyword
void printLogLinesWithKeyword(char logLines[][MAX_LOG_LINE_LENGTH], int lineCount, const char *keyword, int index) {
    if (index >= lineCount) {
        return;  // Base case: no more lines to print
    }
    if (strstr(logLines[index], keyword) != NULL) {
        printf("%s", logLines[index]);  // Print the line if keyword is found
    }
    // Recursive call to the next line
    printLogLinesWithKeyword(logLines, lineCount, keyword, index + 1);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <log_file> <keyword>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *logFileName = argv[1];
    const char *keyword = argv[2];
    
    FILE *logFile = fopen(logFileName, "r");
    if (logFile == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char logLines[MAX_LOG_LINES][MAX_LOG_LINE_LENGTH];
    int lineCount = 0;

    // Read log lines recursively
    readLogLines(logFile, logLines, &lineCount);
    fclose(logFile);

    // Analyze log lines for the keyword
    int occurrenceCount = analyzeLogLines(logLines, lineCount, keyword, 0);
    printf("The keyword '%s' was found %d times in the log file.\n", keyword, occurrenceCount);

    // Print log lines containing the keyword
    printf("\nLog lines containing '%s':\n", keyword);
    printLogLinesWithKeyword(logLines, lineCount, keyword, 0);

    return EXIT_SUCCESS;
}