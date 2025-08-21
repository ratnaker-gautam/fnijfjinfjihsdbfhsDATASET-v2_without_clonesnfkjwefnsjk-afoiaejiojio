//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char text[500];
};

int main() {
    FILE *diary;
    int num_entries = 0;
    struct entry entries[MAX_ENTRIES];

    diary = fopen("diary.txt", "a");

    if (diary == NULL) {
        printf("Error: Unable to open diary file.\n");
        exit(1);
    }

    while (num_entries < MAX_ENTRIES) {
        printf("Enter a new diary entry (or type 'done' to finish):\n");
        fflush(stdout);

        char input[500];
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "done") == 0) {
            break;
        }

        strcpy(entries[num_entries].text, input);
        entries[num_entries].timestamp = time(NULL);
        num_entries++;
    }

    fprintf(diary, "Number of entries: %d\n", num_entries);

    for (int i = 0; i < num_entries; i++) {
        fprintf(diary, "Entry %d:\n%s", i + 1, entries[i].text);
        fprintf(diary, "Timestamp: %s", ctime(&entries[i].timestamp));
        fprintf(diary, "\n");
    }

    fclose(diary);

    return 0;
}