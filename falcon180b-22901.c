//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000

struct entry {
    char date[20];
    char time[20];
    char content[500];
};

void add_entry(struct entry *diary) {
    time_t now = time(NULL);
    struct tm *timeinfo = localtime(&now);
    strftime(diary->date, 20, "%Y-%m-%d", timeinfo);
    strftime(diary->time, 20, "%H:%M:%S", timeinfo);

    printf("Enter your entry for %s %s:\n", diary->date, diary->time);
    fgets(diary->content, 500, stdin);
    diary->content[strcspn(diary->content, "\n")] = '\0';
}

void view_entries(struct entry *diary) {
    printf("Entries:\n");
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (diary[i].content[0]!= '\0') {
            printf("%s %s - %s\n", diary[i].date, diary[i].time, diary[i].content);
        }
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];

    srand(time(0));
    for (int i = 0; i < MAX_ENTRIES; i++) {
        diary[i].content[0] = '\0';
    }

    int choice;
    do {
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_entry(&diary[MAX_ENTRIES - 1]);
            break;
        case 2:
            view_entries(diary);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}