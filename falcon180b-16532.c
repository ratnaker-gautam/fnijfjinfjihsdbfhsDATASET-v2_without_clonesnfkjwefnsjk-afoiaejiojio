//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

int main() {
    FILE *diary;
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char filename[20];
    time_t now;

    srand(time(NULL));
    now = time(NULL);

    sprintf(filename, "diary_%ld.txt", now);
    diary = fopen(filename, "w");

    if (diary == NULL) {
        printf("Could not open diary file.\n");
        exit(1);
    }

    printf("Welcome to your digital diary. Press enter to start.\n");
    getchar();

    while (num_entries < MAX_ENTRIES) {
        printf("Write your thoughts:\n");
        fgets(entries[num_entries].text, MAX_ENTRY_LENGTH, stdin);
        entries[num_entries].timestamp = time(NULL);
        num_entries++;
    }

    fprintf(diary, "Digital Diary\n\n");
    for (int i = 0; i < num_entries; i++) {
        fprintf(diary, "Entry %d: %s", i+1, entries[i].text);
        fprintf(diary, "Timestamp: %s", ctime(&entries[i].timestamp));
        fprintf(diary, "\n\n");
    }

    fclose(diary);
    printf("Your diary has been saved.\n");

    return 0;
}