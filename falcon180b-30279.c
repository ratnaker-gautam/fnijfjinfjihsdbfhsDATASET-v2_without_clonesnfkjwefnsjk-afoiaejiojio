//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 256
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 50

typedef struct {
    char *keyword;
    int count;
} Keyword;

typedef struct {
    char *log_entry;
    int length;
} LogEntry;

Keyword keywords[MAX_KEYWORDS];
LogEntry log_entries[MAX_LOG_ENTRIES];
int num_keywords = 0;
int num_log_entries = 0;

void add_keyword(char *keyword) {
    if (num_keywords >= MAX_KEYWORDS) {
        printf("Error: Maximum number of keywords reached.\n");
        exit(1);
    }
    num_keywords++;
    keywords[num_keywords - 1].keyword = strdup(keyword);
    keywords[num_keywords - 1].count = 0;
}

void add_log_entry(char *log_entry) {
    if (num_log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Maximum number of log entries reached.\n");
        exit(1);
    }
    num_log_entries++;
    log_entries[num_log_entries - 1].log_entry = strdup(log_entry);
    log_entries[num_log_entries - 1].length = strlen(log_entry);
}

void analyze_log_entries() {
    int i, j;
    for (i = 0; i < num_keywords; i++) {
        for (j = 0; j < num_log_entries; j++) {
            if (strstr(log_entries[j].log_entry, keywords[i].keyword)) {
                keywords[i].count++;
            }
        }
    }
}

void print_results() {
    int i;
    for (i = 0; i < num_keywords; i++) {
        printf("Keyword: %s\n", keywords[i].keyword);
        printf("Count: %d\n\n", keywords[i].count);
    }
}

int main() {
    char *log_file = "logfile.txt";
    FILE *fp = fopen(log_file, "r");
    char line[MAX_LOG_ENTRY_LENGTH];
    char *keyword;
    int i;

    if (fp == NULL) {
        printf("Error: Unable to open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, fp)!= NULL) {
        add_log_entry(line);
    }

    fclose(fp);

    printf("Enter keywords to search for (enter 'done' when finished):\n");
    keyword = fgets(line, MAX_LOG_ENTRY_LENGTH, stdin);

    while (strcmp(keyword, "done")!= 0) {
        add_keyword(keyword);
        printf("Enter another keyword to search for (enter 'done' when finished):\n");
        keyword = fgets(line, MAX_LOG_ENTRY_LENGTH, stdin);
    }

    analyze_log_entries();
    print_results();

    return 0;
}