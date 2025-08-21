//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[20];
    char time[20];
    char content[MAX_ENTRY_LENGTH];
};

struct entry diary[MAX_ENTRIES];
int num_entries = 0;

void print_entry(int index) {
    printf("%s %s:\n%s\n", diary[index].date, diary[index].time, diary[index].content);
}

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", diary[num_entries].date);

    printf("Enter time (HH:MM:SS): ");
    scanf("%s", diary[num_entries].time);

    printf("Enter content:\n");
    fgets(diary[num_entries].content, MAX_ENTRY_LENGTH, stdin);

    num_entries++;
    printf("Entry added.\n");
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("Deleting entry %d...\n", index);
    for (int i = index; i < num_entries - 1; i++) {
        strcpy(diary[i].date, diary[i + 1].date);
        strcpy(diary[i].time, diary[i + 1].time);
        strcpy(diary[i].content, diary[i + 1].content);
    }
    num_entries--;
}

void view_entries() {
    printf("Diary entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d. %s %s:\n%s\n", i + 1, diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Digital Diary!\n");

    while (1) {
        printf("\n1. Add entry\n2. View entries\n3. Delete entry\n4. Exit\n");
        int choice = rand() % 4;
        switch (choice) {
            case 0:
                add_entry();
                break;
            case 1:
                view_entries();
                break;
            case 2:
                int index;
                printf("Enter entry index to delete: ");
                scanf("%d", &index);
                delete_entry(index);
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}