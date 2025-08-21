//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 50

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

void read_keywords(Keyword *keywords, int num_keywords) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int i = 0;

    if ((fp = fopen("keywords.txt", "r")) == NULL) {
        printf("Error: could not open file 'keywords.txt'\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        strcpy(keywords[i].keyword, line);
        i++;
    }

    fclose(fp);
}

void analyze_log(char *log_file, Keyword *keywords, int num_keywords) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    int i, j, found_keyword = 0;

    if ((fp = fopen(log_file, "r")) == NULL) {
        printf("Error: could not open file '%s'\n", log_file);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        token = strtok(line, " ");

        while (token!= NULL) {
            for (i = 0; i < num_keywords; i++) {
                if (strcasecmp(token, keywords[i].keyword) == 0) {
                    keywords[i].count++;
                    found_keyword = 1;
                    break;
                }
            }

            if (found_keyword) {
                printf("Keyword '%s' found in line:\n%s\n", keywords[i].keyword, line);
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    Keyword keywords[MAX_KEYWORDS];
    int num_keywords = 0;

    if (argc < 3) {
        printf("Usage: %s log_file keywords_file\n", argv[0]);
        exit(1);
    }

    read_keywords(keywords, MAX_KEYWORDS);
    analyze_log(argv[1], keywords, num_keywords);

    return 0;
}