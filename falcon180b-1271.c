//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 1000

struct entry {
    time_t timestamp;
    char content[ENTRY_SIZE];
};

void add_entry(FILE *diary, struct entry *entries, int *num_entries) {
    char input[ENTRY_SIZE];
    printf("Enter your diary entry:\n");
    fgets(input, ENTRY_SIZE, stdin);
    entries[*num_entries].timestamp = time(NULL);
    strncpy(entries[*num_entries].content, input, ENTRY_SIZE - 1);
    fprintf(diary, "%s\n", input);
    (*num_entries)++;
}

void view_entries(FILE *diary, struct entry entries[], int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        fprintf(diary, "Timestamp: %s\nContent:\n%s\n\n", ctime(&entries[i].timestamp), entries[i].content);
    }
}

void search_entries(FILE *diary, struct entry entries[], int num_entries, char *keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].content, keyword)) {
            fprintf(diary, "Timestamp: %s\nContent:\n%s\n\n", ctime(&entries[i].timestamp), entries[i].content);
        }
    }
}

int main() {
    char filename[20] = "diary.txt";
    FILE *diary = fopen(filename, "a+");
    if (diary == NULL) {
        printf("Error opening diary file.\n");
        return 1;
    }

    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("\n1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(diary, entries, &num_entries);
                break;
            case 2:
                view_entries(diary, entries, num_entries);
                break;
            case 3:
                char keyword[ENTRY_SIZE];
                printf("Enter keyword to search: ");
                fgets(keyword, ENTRY_SIZE, stdin);
                search_entries(diary, entries, num_entries, keyword);
                break;
            case 4:
                fclose(diary);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}