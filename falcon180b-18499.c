//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
} Entry;

void init_diary(FILE *diary) {
    rewind(diary);
    fseek(diary, 0, SEEK_END);
    fprintf(diary, "Digital Diary\n");
    fseek(diary, 0, SEEK_SET);
}

int read_entries(FILE *diary, Entry entries[]) {
    int count = 0;
    while (count < MAX_ENTRIES && fgets(entries[count].text, MAX_ENTRY_LENGTH, diary)!= NULL) {
        count++;
    }
    return count;
}

void write_entry(FILE *diary, const char *text) {
    time_t now = time(NULL);
    fprintf(diary, "%s\n", ctime(&now));
    fprintf(diary, "%s", text);
}

int main() {
    char filename[32] = "diary.txt";
    FILE *diary = fopen(filename, "a+");

    if (diary == NULL) {
        printf("Cannot open diary file.\n");
        return 1;
    }

    init_diary(diary);

    Entry entries[MAX_ENTRIES];
    int entry_count = read_entries(diary, entries);

    while (1) {
        printf("Digital Diary\n");
        printf("--------------------\n");
        for (int i = 0; i < entry_count; i++) {
            printf("%s", entries[i].text);
        }
        printf("\n");

        char input[MAX_ENTRY_LENGTH];
        printf("Enter your thoughts: ");
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        write_entry(diary, input);
        rewind(diary);
        fseek(diary, 0, SEEK_END);

        entry_count = read_entries(diary, entries);
    }

    fclose(diary);
    return 0;
}