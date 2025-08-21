//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

void add_entry(diary_entry* diary) {
    int i = 0;
    while (i < MAX_ENTRIES && diary[i].date[0]!= '\0') {
        i++;
    }
    if (i == MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }
    printf("Enter the date (dd/mm/yyyy): ");
    scanf("%s", diary[i].date);
    printf("Enter your entry:\n");
    fgets(diary[i].entry, MAX_ENTRY_LENGTH, stdin);
    diary[i].entry[strcspn(diary[i].entry, "\n")] = '\0';
    printf("Entry added successfully!\n");
}

void view_entry(diary_entry* diary) {
    int i = 0;
    while (i < MAX_ENTRIES && diary[i].date[0]!= '\0') {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
        i++;
    }
}

void search_entry(diary_entry* diary) {
    char search_date[20];
    printf("Enter the date to search (dd/mm/yyyy): ");
    scanf("%s", search_date);
    int i = 0;
    while (i < MAX_ENTRIES && diary[i].date[0]!= '\0') {
        if (strcmp(search_date, diary[i].date) == 0) {
            printf("%s - %s\n", diary[i].date, diary[i].entry);
        }
        i++;
    }
}

int main() {
    diary_entry diary[MAX_ENTRIES];
    int choice;
    srand(time(NULL));
    for (int i = 0; i < MAX_ENTRIES; i++) {
        diary[i].date[0] = '\0';
        diary[i].entry[0] = '\0';
    }
    while (1) {
        printf("1. Add entry\n2. View entries\n3. Search entry\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_entry(diary);
                break;
            case 2:
                view_entry(diary);
                break;
            case 3:
                search_entry(diary);
                break;
            case 4:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}