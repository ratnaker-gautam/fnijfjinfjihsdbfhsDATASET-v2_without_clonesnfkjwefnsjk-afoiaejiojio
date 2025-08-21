//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_NUMBER_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} Entry;

int main() {
    FILE *file;
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Open the phone book file for reading
    file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("Error opening phonebook.txt\n");
        return 1;
    }

    // Read each entry from the file
    char line[MAX_NAME_LEN + MAX_NUMBER_LEN + 3];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name_start = strchr(line, ',');
        if (name_start == NULL) {
            printf("Invalid entry: %s\n", line);
            continue;
        }
        *name_start = '\0';
        name_start++;
        char *number_end = strchr(name_start, ',');
        if (number_end == NULL) {
            printf("Invalid entry: %s\n", line);
            continue;
        }
        *number_end = '\0';
        strcpy(entries[num_entries].name, line);
        strcpy(entries[num_entries].number, number_end + 1);
        num_entries++;
    }

    // Sort the entries alphabetically by name
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(entries[i].name, entries[j].name) > 0) {
                Entry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }

    // Write the sorted entries to the file
    file = fopen("phonebook.txt", "w");
    if (file == NULL) {
        printf("Error opening phonebook.txt\n");
        return 1;
    }
    for (int i = 0; i < num_entries; i++) {
        fprintf(file, "%s,%s\n", entries[i].name, entries[i].number);
    }
    fclose(file);

    printf("Phone book sorted successfully!\n");

    return 0;
}