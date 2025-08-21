//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple linked list to store log entries
typedef struct log_entry {
    char *message;
    struct log_entry *next;
} log_entry;

// A linked list to store log categories
typedef struct log_category {
    char *name;
    log_entry *entries;
    struct log_category *next;
} log_category;

// A log analyzer
typedef struct log_analyzer {
    log_category *categories;
} log_analyzer;

// Create a new log analyzer
log_analyzer *log_analyzer_new() {
    log_analyzer *analyzer = malloc(sizeof(log_analyzer));
    if (analyzer == NULL) {
        return NULL;
    }

    analyzer->categories = NULL;

    return analyzer;
}

// Free a log analyzer
void log_analyzer_free(log_analyzer *analyzer) {
    log_category *category = analyzer->categories;
    while (category != NULL) {
        log_entry *entry = category->entries;
        while (entry != NULL) {
            free(entry->message);
            entry = entry->next;
        }

        free(category->name);
        free(category);

        category = category->next;
    }

    free(analyzer);
}

// Add a log entry to a log analyzer
int log_analyzer_add_entry(log_analyzer *analyzer, char *category, char *message) {
    log_category *cat = analyzer->categories;
    while (cat != NULL) {
        if (strcmp(cat->name, category) == 0) {
            break;
        }

        cat = cat->next;
    }

    if (cat == NULL) {
        cat = malloc(sizeof(log_category));
        if (cat == NULL) {
            return -1;
        }

        cat->name = malloc(strlen(category) + 1);
        if (cat->name == NULL) {
            free(cat);
            return -1;
        }

        strcpy(cat->name, category);
        cat->entries = NULL;
        cat->next = analyzer->categories;
        analyzer->categories = cat;
    }

    log_entry *entry = malloc(sizeof(log_entry));
    if (entry == NULL) {
        return -1;
    }

    entry->message = malloc(strlen(message) + 1);
    if (entry->message == NULL) {
        free(entry);
        return -1;
    }

    strcpy(entry->message, message);
    entry->next = cat->entries;
    cat->entries = entry;

    return 0;
}

// Print the log analyzer to a file
int log_analyzer_print(log_analyzer *analyzer, FILE *file) {
    log_category *category = analyzer->categories;
    while (category != NULL) {
        fprintf(file, "%s:\n", category->name);

        log_entry *entry = category->entries;
        while (entry != NULL) {
            fprintf(file, "  %s\n", entry->message);

            entry = entry->next;
        }

        category = category->next;
    }

    return 0;
}

// Main function
int main() {
    log_analyzer *analyzer = log_analyzer_new();
    if (analyzer == NULL) {
        return -1;
    }

    // Add some log entries
    log_analyzer_add_entry(analyzer, "Error", "An error occurred");
    log_analyzer_add_entry(analyzer, "Warning", "A warning was issued");
    log_analyzer_add_entry(analyzer, "Info", "Some information was logged");

    // Print the log analyzer to a file
    FILE *file = fopen("log.txt", "w");
    if (file == NULL) {
        log_analyzer_free(analyzer);
        return -1;
    }

    log_analyzer_print(analyzer, file);

    fclose(file);

    // Free the log analyzer
    log_analyzer_free(analyzer);

    return 0;
}