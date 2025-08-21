//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

struct entry {
    time_t timestamp;
    char text[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry *diary, int num_entries, char *text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    time(&diary[num_entries].timestamp);
    strncpy(diary[num_entries].text, text, MAX_ENTRY_LENGTH);
    num_entries++;
}

void print_entry(struct entry entry) {
    printf("%s - %s\n", ctime(&entry.timestamp), entry.text);
}

void print_diary(struct entry *diary, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        print_entry(diary[i]);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));

    while (1) {
        printf("1. Add entry\n");
        printf("2. Print diary\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char text[MAX_ENTRY_LENGTH];
                printf("Enter your entry: ");
                fgets(text, MAX_ENTRY_LENGTH, stdin);
                add_entry(diary, num_entries, text);
                break;
            case 2:
                print_diary(diary, num_entries);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}