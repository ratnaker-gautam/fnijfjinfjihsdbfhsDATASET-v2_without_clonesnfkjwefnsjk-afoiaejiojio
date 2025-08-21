//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LEN 256

typedef struct {
    char title[ENTRY_LEN];
    char content[ENTRY_LEN];
    time_t timestamp;
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int num_entries = 0;

void save_entry(const char *title, const char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot save entry.\n");
        return;
    }

    strcpy(diary[num_entries].title, title);
    strcpy(diary[num_entries].content, content);
    diary[num_entries].timestamp = time(NULL);

    num_entries++;
}

void print_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("\nTitle: %s\n", diary[index].title);
    printf("Content: %s\n", diary[index].content);
    printf("Timestamp: %s", ctime(&diary[index].timestamp));
}

int main() {
    char title[ENTRY_LEN];
    char content[ENTRY_LEN];
    int choice, index;

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add Entry\n");
        printf("2. View Entry\n");
        printf("3. Delete Entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%[^\n]", content);
                save_entry(title, content);
                break;

            case 2:
                printf("Enter entry index: ");
                scanf("%d", &index);
                print_entry(index);
                break;

            case 3:
                printf("Enter entry index: ");
                scanf("%d", &index);
                if (num_entries > 0 && index >= 0 && index < num_entries) {
                    memmove(&diary[index], &diary[index + 1], sizeof(DiaryEntry) * (num_entries - index - 1));
                    num_entries--;
                }
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}