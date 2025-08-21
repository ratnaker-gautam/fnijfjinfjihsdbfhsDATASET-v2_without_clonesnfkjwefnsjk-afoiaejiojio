//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

FILE *diary_file;
char diary_filename[100];
int num_entries = 0;

void init_diary() {
    time_t now = time(NULL);
    strftime(diary_filename, sizeof(diary_filename), "diary_%Y%m%d.txt", localtime(&now));
    diary_file = fopen(diary_filename, "w");
    if (diary_file == NULL) {
        printf("Error: Could not create diary file.\n");
        exit(1);
    }
}

void write_entry(const char *text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full.\n");
        return;
    }

    struct entry new_entry = { time(NULL), text };
    fwrite(&new_entry, sizeof(struct entry), 1, diary_file);
    num_entries++;
}

void read_entries() {
    rewind(diary_file);
    while (num_entries > 0) {
        struct entry entry;
        fread(&entry, sizeof(struct entry), 1, diary_file);
        printf("%s - %s\n", ctime(&entry.timestamp), entry.text);
        num_entries--;
    }
}

void close_diary() {
    fclose(diary_file);
}

int main() {
    init_diary();

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("> ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "read") == 0) {
            read_entries();
        } else {
            write_entry(input);
        }
    }

    close_diary();
    return 0;
}