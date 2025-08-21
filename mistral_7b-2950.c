//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[256];
} Entry;

Entry diary[MAX_ENTRIES];
int index = 0;

void print_menu() {
    printf("\n============== DIGITAL DIARY ==============\n");
    printf("1. Add a new entry\n");
    printf("2. View the latest entry\n");
    printf("3. View all entries\n");
    printf("4. Delete the latest entry\n");
    printf("5. Exit\n");
}

void add_entry() {
    time_t now;
    struct tm* timeinfo;

    time(&now);
    timeinfo = localtime(&now);

    printf("\nEnter a new entry: ");
    fgets(diary[index].message, sizeof(diary[index].message), stdin);

    diary[index].timestamp = now;
    index++;

    printf("\nNew entry added successfully.\n");
}

void view_latest() {
    if (index > 0) {
        time_t current_time = diary[index-1].timestamp;
        struct tm* timeinfo = localtime(&current_time);

        printf("\n============== LATEST ENTRY ==============\n");
        printf("Timestamp: %d-%02d-%02d %02d:%02d:%02d\n", timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
        printf("Message: %s", diary[index-1].message);
    } else {
        printf("\nNo entries in the diary.\n");
    }
}

void view_all() {
    if (index > 0) {
        printf("\n============== ALL ENTRIES ==============\n");
        for (int i = 0; i < index; i++) {
            time_t current_time = diary[i].timestamp;
            struct tm* timeinfo = localtime(&current_time);

            printf("\n=======================\n");
            printf("Timestamp: %d-%02d-%02d %02d:%02d:%02d\n", timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday, timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
            printf("Message: %s", diary[i].message);
        }
    } else {
        printf("\nNo entries in the diary.\n");
    }
}

void delete_latest() {
    if (index > 0) {
        index--;
        printf("\nEntry deleted successfully.\n");
    } else {
        printf("\nNo entries to delete.\n");
    }
}

int main() {
    int choice;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                view_latest();
                break;
            case 3:
                view_all();
                break;
            case 4:
                delete_latest();
                break;
            case 5:
                exit(0);
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}