//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char content[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

void add_entry(struct entry* entries, int num_entries, char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Too many entries. Please delete some before adding a new one.\n");
        return;
    }
    entries[num_entries].content[0] = '\0';
    strncat(entries[num_entries].content, content, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void delete_entry(struct entry* entries, int num_entries, int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }
    for (int i = index; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
    }
    num_entries--;
}

void view_entries(struct entry* entries, int num_entries) {
    printf("Entry ID | Timestamp | Content\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d | %s | %s\n", i + 1, ctime(&entries[i].timestamp), entries[i].content);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    srand(time(NULL));
    int seed = rand();
    printf("Welcome to the Digital Diary, powered by AI technology!\n");
    printf("Your diary seed is %d. Keep it safe, as it cannot be recovered if lost.\n", seed);

    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter your thoughts (or type 'view' to view entries, 'delete' to delete an entry, or 'exit' to quit):\n");
        scanf("%s", input);

        if (strcmp(input, "view") == 0) {
            view_entries(entries, num_entries);
        } else if (strcmp(input, "delete") == 0) {
            printf("Enter the ID of the entry you want to delete:\n");
            int index;
            scanf("%d", &index);
            delete_entry(entries, num_entries, index - 1);
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            add_entry(entries, num_entries, input);
        }
    }

    return 0;
}