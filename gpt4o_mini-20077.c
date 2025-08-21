//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

const char *spam_keywords[] = {
    "free", "winner", "congratulations", "click", "urgent",
    "act now", "exclusive deal", "promotion", "money-back", 
    "guarantee", "cash prize", "discount", "win", "limited time", 
    "offer", "satisfaction"
};

int is_spam(const char *line) {
    int spam_count = 0;
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        for (int i = 0; i < sizeof(spam_keywords) / sizeof(spam_keywords[0]); i++) {
            // Convert to lowercase for comparison
            char keyword[strlen(spam_keywords[i]) + 1];
            strcpy(keyword, spam_keywords[i]);
            for (int j = 0; j < strlen(keyword); j++) {
                keyword[j] = tolower(keyword[j]);
            }

            if (strcasecmp(token, keyword) == 0) {
                spam_count++;
                break; // No need to check other keywords if one matches
            }
        }
        token = strtok(NULL, " ");
    }

    return spam_count;
}

void check_spam_in_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        return;
    }

    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = 0;

    while (fgets(lines[line_count], MAX_LENGTH, file) && line_count < MAX_LINES - 1) {
        line_count++;
    }
    
    fclose(file);

    printf("Analyzing %d lines...\n", line_count);
    for (int i = 0; i < line_count; i++) {
        char line_copy[MAX_LENGTH];
        strcpy(line_copy, lines[i]);
        
        if (is_spam(line_copy) > 0) {
            printf("Line %d: SPAM detected: %s", i + 1, lines[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    check_spam_in_file(argv[1]);

    return EXIT_SUCCESS;
}