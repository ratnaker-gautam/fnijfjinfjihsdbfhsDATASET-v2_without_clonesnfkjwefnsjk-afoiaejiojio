//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum line length for the log file
#define MAX_LINE_LENGTH 1024

// Define the maximum number of lines to be read from the log file
#define MAX_LINES_TO_READ 1000

// Define the maximum number of words to be extracted from each line
#define MAX_WORDS_PER_LINE 10

// Define the maximum length of each word
#define MAX_WORD_LENGTH 256

// Define the structure of a log entry
typedef struct log_entry {
    char *line;
    int line_number;
    char *words[MAX_WORDS_PER_LINE];
    int num_words;
} log_entry;

// Define the structure of a log file
typedef struct log_file {
    char *filename;
    FILE *file;
    log_entry entries[MAX_LINES_TO_READ];
    int num_entries;
} log_file;

// Function to open a log file
log_file *open_log_file(char *filename) {
    log_file *lf = malloc(sizeof(log_file));
    if (lf == NULL) {
        return NULL;
    }

    lf->filename = filename;
    lf->file = fopen(filename, "r");
    if (lf->file == NULL) {
        free(lf);
        return NULL;
    }

    lf->num_entries = 0;

    return lf;
}

// Function to close a log file
void close_log_file(log_file *lf) {
    if (lf == NULL) {
        return;
    }

    if (lf->file != NULL) {
        fclose(lf->file);
    }

    for (int i = 0; i < lf->num_entries; i++) {
        if (lf->entries[i].line != NULL) {
            free(lf->entries[i].line);
        }
        for (int j = 0; j < lf->entries[i].num_words; j++) {
            if (lf->entries[i].words[j] != NULL) {
                free(lf->entries[i].words[j]);
            }
        }
    }

    free(lf);
}

// Function to read a line from a log file
char *read_line(log_file *lf) {
    char *line = malloc(MAX_LINE_LENGTH);
    if (line == NULL) {
        return NULL;
    }

    if (fgets(line, MAX_LINE_LENGTH, lf->file) == NULL) {
        free(line);
        return NULL;
    }

    return line;
}

// Function to extract words from a line
int extract_words(char *line, char *words[], int max_words) {
    int num_words = 0;
    char *word = strtok(line, " ");
    while (word != NULL && num_words < max_words) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    return num_words;
}

// Function to parse a log file
int parse_log_file(log_file *lf) {
    char *line;
    while ((line = read_line(lf)) != NULL) {
        log_entry *le = &lf->entries[lf->num_entries++];
        le->line = line;
        le->line_number = lf->num_entries;
        le->num_words = extract_words(line, le->words, MAX_WORDS_PER_LINE);
    }

    return lf->num_entries;
}

// Function to print a log file
void print_log_file(log_file *lf) {
    for (int i = 0; i < lf->num_entries; i++) {
        log_entry *le = &lf->entries[i];
        printf("%d: %s", le->line_number, le->line);
        for (int j = 0; j < le->num_words; j++) {
            printf(" %s", le->words[j]);
        }
        printf("\n");
    }
}

// Function to search a log file for a keyword
int search_log_file(log_file *lf, char *keyword) {
    int found = 0;
    for (int i = 0; i < lf->num_entries; i++) {
        log_entry *le = &lf->entries[i];
        for (int j = 0; j < le->num_words; j++) {
            if (strcmp(le->words[j], keyword) == 0) {
                printf("%d: %s", le->line_number, le->line);
                found = 1;
            }
        }
    }
    
    return found;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file> <keyword>\n", argv[0]);
        return 1;
    }

    log_file *lf = open_log_file(argv[1]);
    if (lf == NULL) {
        printf("Error opening log file: %s\n", argv[1]);
        return 1;
    }

    if (parse_log_file(lf) == 0) {
        printf("Error parsing log file: %s\n", argv[1]);
        close_log_file(lf);
        return 1;
    }

    int found = search_log_file(lf, argv[2]);
    if (found) {
        printf("Found keyword: %s\n", argv[2]);
    } else {
        printf("Keyword not found: %s\n", argv[2]);
    }

    close_log_file(lf);

    return 0;
}