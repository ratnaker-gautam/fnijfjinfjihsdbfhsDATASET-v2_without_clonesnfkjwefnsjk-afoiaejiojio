//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

FILE *diary;
struct entry entries[MAX_ENTRIES];
int num_entries;

void init() {
    diary = fopen("diary.txt", "r");
    if (diary == NULL) {
        diary = fopen("diary.txt", "w");
        fprintf(diary, "Welcome to the Digital Diary!\n\n");
        fclose(diary);
        diary = fopen("diary.txt", "r");
    }
    num_entries = 0;
    rewind(diary);
}

void read_entries() {
    char line[MAX_ENTRY_LENGTH];
    while (fgets(line, MAX_ENTRY_LENGTH, diary)!= NULL) {
        struct entry entry;
        sscanf(line, "%ld %s", &entry.timestamp, entry.text);
        entries[num_entries++] = entry;
    }
    fclose(diary);
}

void write_entry(const char *text) {
    time_t timestamp = time(NULL);
    fprintf(diary, "%ld %s\n", timestamp, text);
    fflush(diary);
}

void show_entries() {
    for (int i = 0; i < num_entries; i++) {
        struct entry entry = entries[i];
        printf("%s (%ld)\n%s\n\n", ctime(&entry.timestamp), entry.timestamp, entry.text);
    }
}

int main() {
    init();
    show_entries();

    char input[MAX_ENTRY_LENGTH];
    while (fgets(input, MAX_ENTRY_LENGTH, stdin)!= NULL) {
        if (strlen(input) > 0 && input[0]!= '\n') {
            write_entry(input);
        }
    }

    show_entries();
    fclose(diary);
    return 0;
}