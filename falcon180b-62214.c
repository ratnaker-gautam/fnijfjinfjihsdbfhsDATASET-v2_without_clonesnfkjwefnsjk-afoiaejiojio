//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 500
#define MAX_ENTRY_LENGTH 1024

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

void add_entry(FILE *diary, char *text) {
    struct entry entry;
    time(&entry.timestamp);
    strncpy(entry.text, text, MAX_ENTRY_LENGTH - 1);
    fseek(diary, 0, SEEK_END);
    fwrite(&entry, sizeof(struct entry), 1, diary);
}

void read_entries(FILE *diary, int count, void (*callback)(time_t, char *)) {
    struct entry entry;
    rewind(diary);
    while (fread(&entry, sizeof(struct entry), 1, diary) == 1 && count > 0) {
        callback(entry.timestamp, entry.text);
        count--;
    }
}

int main() {
    FILE *diary;
    diary = fopen("diary.dat", "a+");

    if (diary == NULL) {
        printf("Error opening diary file.\n");
        return 1;
    }

    char text[MAX_ENTRY_LENGTH];

    while (1) {
        printf("Enter your thoughts: ");
        fgets(text, MAX_ENTRY_LENGTH, stdin);

        add_entry(diary, text);

        printf("Thoughts saved.\n");
    }

    fclose(diary);
    return 0;
}