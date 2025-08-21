//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// function to generate a unique ID
unsigned long generate_id() {
    time_t t;
    srand((unsigned) time(&t));
    return (unsigned long) rand();
}

// function to add an entry to the diary
void add_entry(char *entry) {
    char filename[20];
    sprintf(filename, "diary.txt");

    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(file, "%lu: %s\n", generate_id(), entry);
    fclose(file);
}

// function to read entries from the diary
void read_entries() {
    char filename[20];
    sprintf(filename, "diary.txt");

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        printf("%s\n", line);
    }

    fclose(file);
}

int main() {
    char entry[100];
    while (1) {
        printf("Enter an entry (or 'q' to quit): ");
        fgets(entry, sizeof(entry), stdin);
        if (strncmp(entry, "q", 1) == 0) {
            break;
        }
        add_entry(entry);
    }

    read_entries();

    return 0;
}