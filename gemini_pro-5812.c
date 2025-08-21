//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROMEO_DIARY_SIZE 1024
#define JULIET_DIARY_SIZE 1024

struct DiaryEntry {
    time_t timestamp;
    char* message;
};

struct Diary {
    struct DiaryEntry entries[ROMEO_DIARY_SIZE + JULIET_DIARY_SIZE];
    int numEntries;
};

static void addEntry(struct Diary *diary, const char *message) {
    struct DiaryEntry *entry = &diary->entries[diary->numEntries];
    entry->timestamp = time(NULL);
    entry->message = strdup(message);
    diary->numEntries++;
}

static void readEntry(struct DiaryEntry *entry) {
    printf("%s\n", entry->message);
}

int main(void) {
    struct Diary romeoDiary, julietDiary;

    romeoDiary.numEntries = 0;
    julietDiary.numEntries = 0;

    addEntry(&romeoDiary, "Oh, Juliet, I love thee!");
    addEntry(&julietDiary, "Romeo, my dearest love!");

    while (1) {
        int choice;
        printf("Choose a diary to read:\n1. Romeo's diary\n2. Juliet's diary\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < romeoDiary.numEntries; i++) {
                    readEntry(&romeoDiary.entries[i]);
                }
                break;
            case 2:
                for (int i = 0; i < julietDiary.numEntries; i++) {
                    readEntry(&julietDiary.entries[i]);
                }
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        printf("Do you want to add a new entry? (y/n)\n");
        char answer[2];
        scanf("%s", answer);

        if (strcmp(answer, "y") == 0) {
            char message[1024];
            printf("Enter your message:\n");
            scanf(" %[^\n]", message);

            printf("Choose a diary to add the entry to:\n1. Romeo's diary\n2. Juliet's diary\n");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    addEntry(&romeoDiary, message);
                    break;
                case 2:
                    addEntry(&julietDiary, message);
                    break;
                default:
                    printf("Invalid choice.\n");
                    break;
            }
        } else {
            break;
        }
    }

    return 0;
}