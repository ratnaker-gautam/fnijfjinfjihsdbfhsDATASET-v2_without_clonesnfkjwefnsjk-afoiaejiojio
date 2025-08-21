//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_FILE_SIZE 1000000
#define MAX_LOG_ENTRY_SIZE 1024
#define MAX_KEYWORDS 10

typedef struct {
    char keyword[MAX_KEYWORDS][MAX_LOG_ENTRY_SIZE];
    int count[MAX_KEYWORDS];
} Keyword;

int main() {
    FILE *log_file;
    char log_entry[MAX_LOG_ENTRY_SIZE];
    Keyword keyword;
    int keyword_count = 0;
    int i;

    // Initialize keyword struct
    for (i = 0; i < MAX_KEYWORDS; i++) {
        keyword.count[i] = 0;
        strcpy(keyword.keyword[i], "");
    }

    // Open log file
    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Read log file
    while (fgets(log_entry, MAX_LOG_ENTRY_SIZE, log_file)!= NULL) {
        // Remove trailing newline character
        log_entry[strcspn(log_entry, "\n")] = '\0';

        // Convert to lowercase
        for (i = 0; i < strlen(log_entry); i++) {
            log_entry[i] = tolower(log_entry[i]);
        }

        // Check for keywords
        for (i = 0; i < MAX_KEYWORDS; i++) {
            if (strstr(log_entry, keyword.keyword[i])!= NULL) {
                keyword.count[i]++;
            }
        }
    }

    // Close log file
    fclose(log_file);

    // Print keyword counts
    printf("Keyword Counts:\n");
    for (i = 0; i < MAX_KEYWORDS; i++) {
        if (keyword.count[i] > 0) {
            printf("Keyword %d: %d\n", i + 1, keyword.count[i]);
        }
    }

    return 0;
}