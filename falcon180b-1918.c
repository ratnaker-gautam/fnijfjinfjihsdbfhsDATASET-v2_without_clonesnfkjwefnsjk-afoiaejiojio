//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 500
#define MAX_KEYWORDS 50
#define MAX_KEYWORD_LENGTH 50

typedef struct {
    char *keyword;
    int count;
} KeywordCount;

void process_log_entry(char *entry, KeywordCount *keywords) {
    char *word = strtok(entry, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_KEYWORDS; i++) {
            if (strcmp(word, keywords[i].keyword) == 0) {
                keywords[i].count++;
                break;
            }
        }
        if (i == MAX_KEYWORDS) {
            if (keywords->count < MAX_KEYWORDS) {
                strcpy(keywords[keywords->count].keyword, word);
                keywords[keywords->count].count = 1;
                keywords->count++;
            }
        }
        word = strtok(NULL, " ");
    }
}

void print_keyword_counts(KeywordCount *keywords) {
    printf("Keyword Counts:\n");
    for (int i = 0; i < keywords->count; i++) {
        printf("%s: %d\n", keywords[i].keyword, keywords[i].count);
    }
}

int main() {
    FILE *logfile = fopen("logfile.txt", "r");
    if (logfile == NULL) {
        printf("Log file not found.\n");
        return 1;
    }

    char log_entry[MAX_LOG_ENTRY_LENGTH];
    int entry_count = 0;

    KeywordCount keywords[MAX_KEYWORDS];
    int keyword_count = 0;

    while (fgets(log_entry, MAX_LOG_ENTRY_LENGTH, logfile)!= NULL) {
        if (entry_count >= MAX_LOG_ENTRIES) {
            printf("Max log entries reached.\n");
            break;
        }
        process_log_entry(log_entry, keywords);
        entry_count++;
    }

    fclose(logfile);

    if (entry_count == 0) {
        printf("No log entries found.\n");
        return 1;
    }

    print_keyword_counts(keywords);

    return 0;
}