//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: single-threaded
// This program is designed to analyze a log file and extract useful information from it.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} KeywordInfo;

int main(int argc, char *argv[]) {
    FILE *log_file;
    char line[MAX_LINE_LENGTH];
    char keyword[MAX_KEYWORD_LENGTH];
    KeywordInfo keyword_info[MAX_NUM_KEYWORDS];
    int num_keywords = 0;
    int i;

    // Open the log file for reading
    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    // Get user input for keywords to search for
    printf("Enter keywords to search for (up to %d):\n", MAX_NUM_KEYWORDS - 1);
    for (i = 0; i < MAX_NUM_KEYWORDS - 1; i++) {
        if (fgets(keyword, MAX_KEYWORD_LENGTH, stdin) == NULL) {
            printf("Error: could not read keyword.\n");
            exit(1);
        }
        keyword[strcspn(keyword, "\n")] = '\0';
        strcpy(keyword_info[i].keyword, keyword);
        keyword_info[i].count = 0;
        num_keywords++;
    }

    // Read the log file and count occurrences of keywords
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        for (i = 0; i < num_keywords; i++) {
            if (strstr(line, keyword_info[i].keyword)!= NULL) {
                keyword_info[i].count++;
            }
        }
    }

    // Print the results
    printf("Keyword Counts:\n");
    for (i = 0; i < num_keywords; i++) {
        printf("%s: %d\n", keyword_info[i].keyword, keyword_info[i].count);
    }

    // Close the log file
    fclose(log_file);

    return 0;
}