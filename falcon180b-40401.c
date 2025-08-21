//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 10000
#define ENTRY_LENGTH 5000

typedef struct {
    time_t timestamp;
    char entry[ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* time_info = localtime(&now);
    char timestamp_str[20];
    strftime(timestamp_str, 20, "%Y-%m-%d %H:%M:%S", time_info);

    strcpy(entries[num_entries].entry, text);
    entries[num_entries].timestamp = now;
    num_entries++;
}

void display_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].entry);
    }
}

void search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].entry);
        }
    }
}

int main() {
    setbuf(stdout, NULL);

    char choice;
    do {
        printf("\nDigital Diary\n");
        printf("A - Add entry\n");
        printf("D - Display entries\n");
        printf("S - Search entries\n");
        printf("Q - Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case 'A':
                char text[ENTRY_LENGTH];
                printf("Enter your entry: ");
                fgets(text, ENTRY_LENGTH, stdin);
                add_entry(text);
                break;
            case 'D':
                display_entries();
                break;
            case 'S':
                char keyword[ENTRY_LENGTH];
                printf("Enter the keyword to search: ");
                fgets(keyword, ENTRY_LENGTH, stdin);
                search_entries(keyword);
                break;
            case 'Q':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 'Q');

    return 0;
}