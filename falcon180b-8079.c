//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

int main() {
    FILE *diary;
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;
    char filename[MAX_ENTRY_LENGTH];
    char input[MAX_ENTRY_LENGTH];
    time_t now;

    printf("Welcome to your digital diary!\n");

    time(&now);
    strftime(filename, MAX_ENTRY_LENGTH, "diary_%Y%m%d_%H%M%S.txt", localtime(&now));
    diary = fopen(filename, "a");

    if (diary == NULL) {
        printf("Error: Could not create diary file.\n");
        return 1;
    }

    while (1) {
        printf("\n");
        printf("Date and time: ");
        strftime(input, MAX_ENTRY_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));
        printf("%s\n", input);

        printf("What's on your mind?\n");
        fgets(input, MAX_ENTRY_LENGTH, stdin);

        if (strlen(input) == 0) {
            printf("Empty entry skipped.\n");
            continue;
        }

        if (num_entries >= MAX_ENTRIES) {
            printf("Diary is full. Exiting.\n");
            break;
        }

        entries[num_entries].timestamp = now;
        strcpy(entries[num_entries].text, input);
        num_entries++;

        fprintf(diary, "%s\n", input);
        fflush(diary);

        printf("Entry saved.\n");
    }

    fclose(diary);

    return 0;
}