//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);

    strftime(diary[num_entries].date, 20, "%m/%d/%Y", tm);
    strftime(diary[num_entries].time, 20, "%I:%M %p", tm);

    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH - 1);
    diary[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';

    printf("Entry added: %s\n", diary[num_entries].content);
}

void view_entries(struct entry* diary, int num_entries) {
    printf("Digital Diary\n");
    printf("=================\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n%s\n\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    printf("Welcome to your digital diary!\n");

    while (1) {
        printf("\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        printf("\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char content[MAX_ENTRY_LENGTH];
            printf("Enter your entry:\n");
            fgets(content, MAX_ENTRY_LENGTH, stdin);

            add_entry(diary, num_entries, content);
            num_entries++;

            break;

        case 2:
            view_entries(diary, num_entries);
            break;

        case 3:
            printf("Goodbye!\n");
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}