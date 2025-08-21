//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[30];
    char time[30];
    char content[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    time_t now = time(NULL);
    struct tm* timeinfo = localtime(&now);

    strftime(diary[num_entries].date, 30, "%Y-%m-%d", timeinfo);
    strftime(diary[num_entries].time, 30, "%H:%M:%S", timeinfo);

    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH);
    diary[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';

    printf("Entry added:\nDate: %s\nTime: %s\nContent: %s\n", diary[num_entries].date, diary[num_entries].time, diary[num_entries].content);
}

void view_entries(struct entry* diary, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\nDate: %s\nTime: %s\nContent: %s\n\n", i+1, diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    for (int i = 0; i < MAX_ENTRIES; i++) {
        diary[i].date[0] = '\0';
        diary[i].time[0] = '\0';
        diary[i].content[0] = '\0';
    }

    int choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char content[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                scanf("%[^\n]", content);
                add_entry(diary, num_entries, content);
                num_entries++;
                break;
            case 2:
                view_entries(diary, num_entries);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}