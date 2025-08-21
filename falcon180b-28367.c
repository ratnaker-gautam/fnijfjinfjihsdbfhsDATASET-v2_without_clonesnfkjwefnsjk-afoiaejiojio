//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRY_LENGTH 200
#define MAX_ENTRIES 100

struct entry {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

FILE *diary_file;

void init_diary_file() {
    diary_file = fopen("diary.txt", "a");
    if (diary_file == NULL) {
        fprintf(stderr, "Error: Could not open diary file.\n");
        exit(1);
    }
}

void write_entry(const char *text) {
    struct entry entry = {.text = text,.timestamp = time(NULL) };
    fwrite(&entry, sizeof(entry), 1, diary_file);
}

void read_entries(void (*callback)(const char *)) {
    rewind(diary_file);
    while (fread(diary_file, sizeof(struct entry), 1, diary_file) == 1) {
        const struct entry *entry = &((struct entry *)malloc(sizeof(struct entry)))[0];
        callback(entry->text);
        free(entry);
    }
}

void delete_diary_file() {
    fclose(diary_file);
    remove("diary.txt");
}

int main() {
    init_diary_file();

    char input[MAX_ENTRY_LENGTH];
    while (fgets(input, MAX_ENTRY_LENGTH, stdin)!= NULL) {
        if (strlen(input) > 0 && input[0]!= '\n') {
            write_entry(input);
        }
    }

    read_entries(printf);

    delete_diary_file();

    return 0;
}