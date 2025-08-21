//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ENTRIES 500
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char date[16];
    char time[8];
    char content[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry diary[MAX_ENTRIES];

void add_entry(char* content) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(diary[num_entries].date, sizeof(diary[num_entries].date), "%Y-%m-%d", tm);
    strftime(diary[num_entries].time, sizeof(diary[num_entries].time), "%H:%M:%S", tm);
    strncpy(diary[num_entries].content, content, MAX_ENTRY_LENGTH - 1);
    diary[num_entries].content[MAX_ENTRY_LENGTH - 1] = '\0';
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s %s\n%s\n", diary[i].date, diary[i].time, diary[i].content);
    }
}

int main() {
    setvbuf(stdout, NULL, _IONBF, 0);

    char username[16];
    printf("Welcome to the Digital Diary!\n");
    printf("Please enter your name: ");
    scanf("%s", username);

    while (1) {
        printf("\n%s's Digital Diary\n", username);
        printf("1. Add an entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        char choice;
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                char content[MAX_ENTRY_LENGTH];
                printf("Enter your entry: ");
                fgets(content, sizeof(content), stdin);
                add_entry(content);
                break;
            case '2':
                print_entries();
                break;
            case '3':
                printf("Goodbye, %s!\n", username);
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}