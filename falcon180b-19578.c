//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct entry {
    time_t timestamp;
    char text[1000];
};

FILE *diary;

void init_diary() {
    diary = fopen("diary.txt", "a");
    if (diary == NULL) {
        printf("Error: could not open diary file.\n");
        exit(1);
    }
}

void write_entry(char *text) {
    time_t now = time(NULL);
    struct entry entry = {now, text};
    fwrite(&entry, sizeof(entry), 1, diary);
}

void read_entries() {
    struct entry entry;
    rewind(diary);
    while (fread(&entry, sizeof(entry), 1, diary) == 1) {
        printf("%s\n", ctime(&entry.timestamp));
        printf("%s\n\n", entry.text);
    }
}

int main() {
    init_diary();

    char input[1000];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        write_entry(input);
        printf("Entry saved.\n");
    }

    read_entries();

    fclose(diary);
    return 0;
}