//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char text[ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void save_entry(const char *text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full.\n");
        return;
    }

    strcpy(entries[num_entries].text, text);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

double average_length() {
    double sum = 0.0;
    int count = 0;

    for (int i = 0; i < num_entries; i++) {
        sum += strlen(entries[i].text) + 1; // +1 for newline character
        count++;
    }

    return sum / count;
}

int main() {
    char input[ENTRY_LENGTH];

    while (1) {
        printf("Enter your diary entry (type 'quit' to exit): ");
        fgets(input, ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0'; // remove newline character
        save_entry(input);

        if (strcmp(input, "quit") == 0) {
            break;
        }
    }

    printf("Statistics:\n");
    printf("Average length of an entry: %.2f characters\n", average_length());

    return 0;
}