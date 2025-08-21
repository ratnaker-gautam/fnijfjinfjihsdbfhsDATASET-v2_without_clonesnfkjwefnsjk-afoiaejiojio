//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 10000

struct entry {
    time_t timestamp;
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(FILE *file, const char *content) {
    struct entry entry;
    time(&entry.timestamp);
    strncpy(entry.content, content, MAX_ENTRY_LENGTH);
    fseek(file, 0, SEEK_END);
    fwrite(&entry, sizeof(struct entry), 1, file);
}

void read_entries(FILE *file, void (*callback)(const struct entry *)) {
    struct entry entry;
    fseek(file, 0, SEEK_SET);
    while (fread(&entry, sizeof(struct entry), 1, file) == 1) {
        callback(&entry);
    }
}

int main(void) {
    char filename[32] = "diary.txt";
    char content[MAX_ENTRY_LENGTH];
    FILE *file = fopen(filename, "a+");

    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    printf("Welcome to Digital Diary!\n");
    while (1) {
        printf("Enter your entry (press enter to save, 'r' to read, 'q' to quit):\n");
        fgets(content, MAX_ENTRY_LENGTH, stdin);
        content[strcspn(content, "\n")] = '\0';

        if (strcmp(content, "") == 0) {
            add_entry(file, content);
            printf("Entry saved.\n");
        } else if (strcmp(content, "r") == 0) {
            read_entries(file, (void (*)(const struct entry *)) printf);
        } else if (strcmp(content, "q") == 0) {
            break;
        }
    }

    fclose(file);
    return 0;
}