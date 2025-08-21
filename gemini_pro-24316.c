//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

typedef struct {
    char *entry;
    time_t timestamp;
} diary_entry_t;

static diary_entry_t entries[MAX_ENTRIES];
static int num_entries = 0;

void add_entry(char *entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full.\n");
        return;
    }

    entries[num_entries].entry = strdup(entry);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("%s\n", entries[i].entry);
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
    }
}

void destroy_entries() {
    for (int i = 0; i < num_entries; i++) {
        free(entries[i].entry);
    }
    num_entries = 0;
}

int main() {
    char input[MAX_ENTRY_LEN];

    printf("Welcome to your paranoid digital diary.\n");
    printf("Enter your entries below. Type 'exit' to quit.\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_ENTRY_LEN, stdin);

        if (strcmp(input, "exit\n") == 0) {
            break;
        } else {
            add_entry(input);
        }
    }

    printf("Your entries have been safely stored.\n");
    print_entries();
    destroy_entries();

    return 0;
}