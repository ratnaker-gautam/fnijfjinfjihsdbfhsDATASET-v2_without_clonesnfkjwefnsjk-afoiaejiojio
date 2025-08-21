//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a diary entry
typedef struct diary_entry {
    char *title;
    char *content;
    char *date;
} diary_entry_t;

// Function to create a new diary entry
diary_entry_t *create_diary_entry(char *title, char *content, char *date) {
    diary_entry_t *entry = malloc(sizeof(diary_entry_t));
    if (entry == NULL) {
        return NULL;
    }

    entry->title = malloc(strlen(title) + 1);
    if (entry->title == NULL) {
        free(entry);
        return NULL;
    }
    strcpy(entry->title, title);

    entry->content = malloc(strlen(content) + 1);
    if (entry->content == NULL) {
        free(entry->title);
        free(entry);
        return NULL;
    }
    strcpy(entry->content, content);

    entry->date = malloc(strlen(date) + 1);
    if (entry->date == NULL) {
        free(entry->title);
        free(entry->content);
        free(entry);
        return NULL;
    }
    strcpy(entry->date, date);

    return entry;
}

// Function to free a diary entry
void free_diary_entry(diary_entry_t *entry) {
    free(entry->title);
    free(entry->content);
    free(entry->date);
    free(entry);
}

// Function to add a new diary entry to a file
int add_diary_entry(char *filename, diary_entry_t *entry) {
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) {
        return -1;
    }

    fprintf(fp, "%s\n", entry->title);
    fprintf(fp, "%s\n", entry->content);
    fprintf(fp, "%s\n\n", entry->date);

    fclose(fp);

    return 0;
}

// Function to read a diary entry from a file
diary_entry_t *read_diary_entry(char *filename, char *title) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    diary_entry_t *entry = NULL;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strcmp(line, title) == 0) {
            entry = malloc(sizeof(diary_entry_t));
            if (entry == NULL) {
                fclose(fp);
                return NULL;
            }

            entry->title = malloc(strlen(line) + 1);
            if (entry->title == NULL) {
                free(entry);
                fclose(fp);
                return NULL;
            }
            strcpy(entry->title, line);

            fgets(line, sizeof(line), fp);
            entry->content = malloc(strlen(line) + 1);
            if (entry->content == NULL) {
                free(entry->title);
                free(entry);
                fclose(fp);
                return NULL;
            }
            strcpy(entry->content, line);

            fgets(line, sizeof(line), fp);
            entry->date = malloc(strlen(line) + 1);
            if (entry->date == NULL) {
                free(entry->title);
                free(entry->content);
                free(entry);
                fclose(fp);
                return NULL;
            }
            strcpy(entry->date, line);

            break;
        }
    }

    fclose(fp);

    return entry;
}

// Function to print a diary entry
void print_diary_entry(diary_entry_t *entry) {
    printf("Title: %s\n", entry->title);
    printf("Content: %s\n", entry->content);
    printf("Date: %s\n", entry->date);
}

// Function to get the current date
char *get_current_date() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    char *date = malloc(11);
    if (date == NULL) {
        return NULL;
    }
    strftime(date, 11, "%Y-%m-%d", tm);
    return date;
}

// Main function
int main() {
    // Create a new digital diary
    char *filename = "diary.txt";
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }
    fclose(fp);

    // Add a new diary entry
    char *title = "My First Diary Entry";
    char *content = "This is my first diary entry. I am so excited to be able to write down my thoughts and feelings. I hope that this diary will help me to process my experiences and grow as a person.";
    char *date = get_current_date();
    diary_entry_t *entry = create_diary_entry(title, content, date);
    if (entry == NULL) {
        return -1;
    }
    add_diary_entry(filename, entry);
    free_diary_entry(entry);

    // Read a diary entry
    char *title2 = "My Second Diary Entry";
    diary_entry_t *entry2 = read_diary_entry(filename, title2);
    if (entry2 == NULL) {
        return -1;
    }
    print_diary_entry(entry2);
    free_diary_entry(entry2);

    return 0;
}