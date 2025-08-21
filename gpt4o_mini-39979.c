//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char content[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary *diary, const char *entry) {
    if (diary->count < MAX_ENTRIES) {
        strncpy(diary->entries[diary->count].content, entry, MAX_LENGTH);
        diary->entries[diary->count].content[MAX_LENGTH - 1] = '\0'; // Safety null termination
        diary->count++;
        printf("An entry hath been penned!\n");
    } else {
        printf("Oh! The diary overflows with words, no more can be saved.\n");
    }
}

void listEntries(DigitalDiary *diary) {
    printf("Behold the entries of thy heart's whispering...\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->entries[i].content);
    }
}

void saveToFile(DigitalDiary *diary, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < diary->count; i++) {
            fprintf(file, "%s\n", diary->entries[i].content);
        }
        fclose(file);
        printf("Your thoughts have been captured in the golden vault of %s.\n", filename);
    } else {
        printf("Alas, the file could not be opened. Dost thou write on stone?\n");
    }
}

void readFromFile(DigitalDiary *diary, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char line[MAX_LENGTH];
        while (fgets(line, sizeof(line), file)) {
            line[strcspn(line, "\n")] = 0;  // Remove newline
            addEntry(diary, line);
        }
        fclose(file);
        printf("The echoes of the past have been drawn into thy present.\n");
    } else {
        printf("Alas, no parchment resides in %s.\n", filename);
    }
}

int main() {
    DigitalDiary myDiary;
    initializeDiary(&myDiary);
    int choice;

    do {
        printf("\nThe Digital Diary - A Chronicle of Romantic Whispers\n");
        printf("1. Add a diary entry\n");
        printf("2. List diary entries\n");
        printf("3. Save diary to file\n");
        printf("4. Read diary from file\n");
        printf("5. Exit\n");
        printf("Choose thy fate: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after number input

        switch (choice) {
            case 1: {
                char entry[MAX_LENGTH];
                printf("Write thy heart's desire: ");
                fgets(entry, sizeof(entry), stdin);
                entry[strcspn(entry, "\n")] = 0;  // Remove newline
                addEntry(&myDiary, entry);
                break;
            }
            case 2:
                listEntries(&myDiary);
                break;
            case 3: {
                char filename[MAX_LENGTH];
                printf("Name the parchment (filename) upon which the secrets shall be penned: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                saveToFile(&myDiary, filename);
                break;
            }
            case 4: {
                char filename[MAX_LENGTH];
                printf("Name the parchment (filename) from which the tales should emerge: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0;  // Remove newline
                readFromFile(&myDiary, filename);
                break;
            }
            case 5:
                printf("Farewell, dear soul!\n");
                break;
            default:
                printf("A choice most curious! Try again...\n");
                break;
        }
    } while (choice != 5);

    return 0;
}