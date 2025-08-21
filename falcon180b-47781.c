//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 256

typedef struct {
    time_t timestamp;
    char entry[ENTRY_LENGTH];
} DiaryEntry;

FILE *diary_file;
DiaryEntry entries[MAX_ENTRIES];
int num_entries = 0;

void init_diary() {
    diary_file = fopen("diary.txt", "a+");
    if (diary_file == NULL) {
        printf("Error: could not open diary file.\n");
        exit(1);
    }
}

void close_diary() {
    fclose(diary_file);
}

void write_entry(const char *entry) {
    DiaryEntry new_entry;
    strncpy(new_entry.entry, entry, ENTRY_LENGTH);
    new_entry.timestamp = time(NULL);

    if (num_entries >= MAX_ENTRIES) {
        printf("Error: diary is full.\n");
        return;
    }

    fseek(diary_file, 0, SEEK_END);
    fwrite(&new_entry, sizeof(DiaryEntry), 1, diary_file);
    num_entries++;
}

void read_entries() {
    fseek(diary_file, 0, SEEK_SET);
    rewind(diary_file);

    int i;
    for (i = 0; i < num_entries; i++) {
        fread(&entries[i], sizeof(DiaryEntry), 1, diary_file);
    }
}

void print_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s (%ld)\n", entries[i].entry, entries[i].timestamp);
    }
}

int main() {
    init_diary();

    char input[ENTRY_LENGTH];
    while (1) {
        printf("Enter your thoughts: ");
        fgets(input, ENTRY_LENGTH, stdin);

        if (strlen(input) == 0) {
            continue;
        }

        write_entry(input);
        printf("Thought saved.\n");
    }

    close_diary();
    return 0;
}