//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEYWORDS 100

typedef struct {
    char *keyword;
    int count;
} Keyword;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    int line_number = 0;
    int keyword_count = 0;
    Keyword keywords[MAX_KEYWORDS];

    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        line_number++;

        // Convert line to lowercase
        for (int i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Check for keywords
        for (int i = 0; i < keyword_count; i++) {
            if (strstr(line, keywords[i].keyword)!= NULL) {
                keywords[i].count++;
            }
        }
    }

    fclose(fp);

    printf("Line number\tKeyword\tCount\n");
    for (int i = 0; i < keyword_count; i++) {
        printf("%d\t%s\t%d\n", line_number, keywords[i].keyword, keywords[i].count);
    }

    return 0;
}