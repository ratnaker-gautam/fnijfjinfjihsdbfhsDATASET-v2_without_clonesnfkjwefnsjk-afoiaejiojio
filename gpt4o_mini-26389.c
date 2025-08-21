//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define SPAM_THRESHOLD 5

int is_spam_keyword(const char *line) {
    const char *spam_keywords[] = {
        "free", "winner", "money", "cash", "prize", "urgent", "winner",
        "click", "now", "subscribe", "buy", "discount", "offer", "limited",
        NULL
    };

    int spam_count = 0;
    char line_copy[MAX_LINE_LENGTH];
    strcpy(line_copy, line);
    
    // Convert line to lowercase for case-insensitive comparison
    for (char *p = line_copy; *p; ++p) *p = tolower(*p);

    for (int i = 0; spam_keywords[i] != NULL; i++) {
        if (strstr(line_copy, spam_keywords[i]) != NULL) {
            spam_count++;
        }
    }

    return spam_count;
}

void process_line(const char *line, int line_number) {
    int spam_count = is_spam_keyword(line);
    
    if (spam_count >= SPAM_THRESHOLD) {
        printf("Line %d: SPAM detected! (%d spam keywords found)\n", line_number, spam_count);
    } else {
        printf("Line %d: No spam detected (Only %d spam keywords found)\n", line_number, spam_count);
    }
}

void read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    while (fgets(line, sizeof(line), file) != NULL) {
        // Remove newline character if present
        line[strcspn(line, "\n")] = 0;
        process_line(line, line_number);
        line_number++;
    }

    fclose(file);
}

void print_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    read_file(argv[1]);
    
    return 0;
}