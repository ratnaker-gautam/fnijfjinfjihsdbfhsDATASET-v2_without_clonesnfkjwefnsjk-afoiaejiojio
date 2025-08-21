//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    char date[20];
    char time[10];
    char content[500];
};

void add_entry(struct entry* diary, int num_entries, char* content) {
    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(diary[num_entries].date, 20, "%Y-%m-%d", t);
    strftime(diary[num_entries].time, 10, "%H:%M:%S", t);
    strcpy(diary[num_entries].content, content);
    num_entries++;
}

void display_entries(struct entry* diary, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s: %s\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    add_entry(diary, num_entries, "Started my digital diary today!");

    while (num_entries < MAX_ENTRIES) {
        int choice = rand() % 3;
        char content[500];

        switch (choice) {
            case 0:
                printf("What's on your mind today?\n");
                fgets(content, 500, stdin);
                strtok(content, "\n");
                add_entry(diary, num_entries, content);
                break;
            case 1:
                printf("Tell me about your day.\n");
                fgets(content, 500, stdin);
                strtok(content, "\n");
                add_entry(diary, num_entries, content);
                break;
            case 2:
                printf("Share a random thought.\n");
                fgets(content, 500, stdin);
                strtok(content, "\n");
                add_entry(diary, num_entries, content);
                break;
        }

        num_entries++;
    }

    display_entries(diary, num_entries);

    return 0;
}