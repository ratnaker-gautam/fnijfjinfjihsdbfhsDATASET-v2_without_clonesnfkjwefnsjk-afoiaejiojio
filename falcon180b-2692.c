//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_NUM_KEYWORDS 10
#define MAX_KEYWORD_SIZE 32

typedef struct {
    char keyword[MAX_KEYWORD_SIZE];
    int count;
} KeywordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    KeywordCount keywords[MAX_NUM_KEYWORDS];
    int num_keywords = 0;
    int i, j;

    // Initialize all keyword counts to zero
    for (i = 0; i < num_keywords; i++) {
        keywords[i].count = 0;
    }

    // Open the log file
    if ((fp = fopen("logfile.txt", "r")) == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    // Read each line of the log file
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        // Tokenize the line
        token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            // Check if the token matches any of the keywords
            for (i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    // Increment the count for the matching keyword
                    keywords[i].count++;
                    break;
                }
            }
            // If no match was found, add the token as a new keyword
            if (i == num_keywords) {
                if (num_keywords >= MAX_NUM_KEYWORDS) {
                    printf("Error: too many keywords.\n");
                    exit(1);
                }
                strncpy(keywords[num_keywords].keyword, token, MAX_KEYWORD_SIZE);
                keywords[num_keywords].keyword[MAX_KEYWORD_SIZE-1] = '\0';
                keywords[num_keywords].count = 1;
                num_keywords++;
            }
            // Move to the next token
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    // Close the log file
    if (fclose(fp)!= 0) {
        printf("Error: could not close log file.\n");
        exit(1);
    }

    // Print the keyword counts
    printf("Keyword\tCount\n");
    for (i = 0; i < num_keywords; i++) {
        printf("%s\t%d\n", keywords[i].keyword, keywords[i].count);
    }

    return 0;
}