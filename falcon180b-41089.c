//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

struct entry {
    time_t timestamp;
    char message[MAX_ENTRY_LENGTH];
};

void add_entry(struct entry* diary, int num_entries, char* message) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary full.\n");
        return;
    }

    time_t now = time(NULL);
    strftime(message + strlen(message), MAX_ENTRY_LENGTH - strlen(message), " [%Y-%m-%d %H:%M:%S]", localtime(&now));
    strcat(message, "\n");

    diary[num_entries].timestamp = now;
    strcpy(diary[num_entries].message, message);
    num_entries++;
}

void print_entries(struct entry* diary, int num_entries) {
    printf("Digital Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s", diary[i].message);
    }
}

int main() {
    struct entry diary[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(diary, num_entries, "Starting my digital diary.\n");

    while (1) {
        char message[MAX_ENTRY_LENGTH];
        printf("Enter your message: ");
        fgets(message, MAX_ENTRY_LENGTH, stdin);

        add_entry(diary, num_entries, message);
        print_entries(diary, num_entries);
    }

    return 0;
}