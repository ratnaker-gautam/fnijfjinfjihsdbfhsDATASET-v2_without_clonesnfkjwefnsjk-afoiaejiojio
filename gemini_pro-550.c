//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LEN_PER_ENTRY 256

typedef struct {
    char entry[MAX_LEN_PER_ENTRY];
    time_t timestamp;
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *entry) {
    if (num_entries == MAX_ENTRIES) {
        printf("Error: Diary is full!\n");
        return;
    }

    strcpy(diary[num_entries].entry, entry);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", diary[i].entry);
        printf("Timestamp: %s\n", ctime(&diary[i].timestamp));
    }
}

void search_entries(char *keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(diary[i].entry, keyword) != NULL) {
            printf("%s\n", diary[i].entry);
            printf("Timestamp: %s\n", ctime(&diary[i].timestamp));
        }
    }
}

int main() {
    // Add some sample entries
    add_entry("Dear diary, today was a great day!");
    add_entry("I went to the park with my friends and had a picnic.");
    add_entry("The weather was beautiful and I had a lot of fun.");
    add_entry("I'm so grateful for my friends and the memories we make together.");
    add_entry("I can't wait to see what tomorrow brings!");

    // Print all entries
    printf("All entries:\n");
    print_entries();

    // Search for entries containing the keyword "park"
    printf("\nEntries containing the keyword \"park\":\n");
    search_entries("park");

    return 0;
}