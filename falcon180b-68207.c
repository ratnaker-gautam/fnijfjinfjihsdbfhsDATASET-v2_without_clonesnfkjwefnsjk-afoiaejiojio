//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

void init() {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("Diary file not found. Creating new file.\n");
        FILE *new_file = fopen("diary.txt", "w");
        fprintf(new_file, "Digital Diary\n\n");
        fclose(new_file);
    } else {
        fclose(file);
    }
}

void add_entry(char *date, char *entry) {
    FILE *file = fopen("diary.txt", "a");
    if (file == NULL) {
        printf("Error: Could not open diary file.\n");
        return;
    }

    fprintf(file, "%s:\n%s\n\n", date, entry);

    fclose(file);
}

void view_entries() {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("Diary file not found.\n");
        return;
    }

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, file)!= NULL) {
        printf("%s", line);
    }

    fclose(file);
}

void search_entries(char *keyword) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("Diary file not found.\n");
        return;
    }

    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, file)!= NULL) {
        if (strstr(line, keyword)!= NULL) {
            printf("%s", line);
        }
    }

    fclose(file);
}

int main() {
    init();

    char date[20];
    time_t now = time(NULL);
    strftime(date, sizeof(date), "%Y-%m-%d", localtime(&now));

    char entry[MAX_ENTRY_LENGTH];
    printf("Enter your diary entry for %s:\n", date);
    fgets(entry, MAX_ENTRY_LENGTH, stdin);

    add_entry(date, entry);

    printf("Entry added successfully!\n");

    return 0;
}