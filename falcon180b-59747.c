//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

struct entry {
    char date[11];
    char time[9];
    char text[MAX_ENTRY_LENGTH];
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry(char* date, char* time, char* text) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].text, text);
    num_entries++;
}

void print_entry(int index) {
    printf("%s %s: %s\n", entries[index].date, entries[index].time, entries[index].text);
}

int main() {
    char input[MAX_ENTRY_LENGTH];
    char date[11];
    char time[9];
    int index = 0;

    while (1) {
        printf("Enter a new diary entry:");
        fgets(input, MAX_ENTRY_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0) {
            continue;
        }

        char* token = strtok(input, " ");
        if (token == NULL) {
            printf("Invalid entry format.\n");
            continue;
        }

        strcpy(date, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Invalid entry format.\n");
            continue;
        }

        strcpy(time, token);
        strcat(time, ":00");

        add_entry(date, time, input);
        printf("Entry added.\n");

        index = num_entries - 1;
        print_entry(index);
    }

    return 0;
}