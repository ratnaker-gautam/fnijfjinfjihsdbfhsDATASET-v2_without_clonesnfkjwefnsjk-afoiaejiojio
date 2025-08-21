//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define DIARY_SIZE 10

typedef struct {
    char title[50];
    char content[200];
    time_t timestamp;
} DiaryEntry;

bool is_full(DiaryEntry diary[DIARY_SIZE]) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].timestamp == 0) {
            return false;
        }
    }
    return true;
}

void init_diary(DiaryEntry diary[DIARY_SIZE]) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary[i].timestamp = 0;
    }
}

void add_entry(DiaryEntry diary[DIARY_SIZE], char *title, char *content) {
    for (int i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].timestamp == 0) {
            strcpy(diary[i].title, title);
            strcpy(diary[i].content, content);
            diary[i].timestamp = time(NULL);
            break;
        }
    }
}

void display_diary(DiaryEntry diary[DIARY_SIZE]) {
    printf("----------------------\n");
    printf("| Title             |\n");
    printf("|--------------------|\n");
    printf("| Content           |\n");
    printf("|--------------------|\n");
    printf("| Timestamp          |\n");
    printf("----------------------\n");

    for (int i = 0; i < DIARY_SIZE; i++) {
        if (diary[i].timestamp != 0) {
            printf("| %-50s | %-190s | %-20s |\n", diary[i].title, diary[i].content, ctime(&diary[i].timestamp));
        }
    }
}

int main() {
    DiaryEntry my_diary[DIARY_SIZE];
    init_diary(my_diary);

    int choice;
    char title[50], content[200];

    do {
        printf("\n1. Add a new entry\n");
        printf("2. Display the diary\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the title of the entry: ");
                scanf("%s", title);
                printf("Enter the content of the entry: ");
                scanf("%[^\n]s", content);
                add_entry(my_diary, title, content);
                break;
            case 2:
                display_diary(my_diary);
                break;
            case 3:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}