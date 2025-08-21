//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store diary entries
typedef struct {
    char date[20];
    char entry[100];
} diary_entry_t;

// Function to read and write diary entries
void read_diary(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open diary file");
        return;
    }

    char line[100];
    while (fgets(line, 100, file) != NULL) {
        diary_entry_t entry;
        sscanf(line, "%19s %99s", entry.date, entry.entry);
        // Print the diary entry
        printf("%s: %s\n", entry.date, entry.entry);
    }

    fclose(file);
}

// Function to write a new diary entry
void write_diary(char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Failed to open diary file");
        return;
    }

    char date[20];
    char entry[100];
    printf("Enter date (mm/dd/yyyy): ");
    fgets(date, 20, stdin);
    printf("Enter entry: ");
    fgets(entry, 100, stdin);

    // Write the diary entry
    fprintf(file, "%s: %s\n", date, entry);

    fclose(file);
}

int main() {
    // Prompt user to enter the diary filename
    char filename[50];
    printf("Enter the name of the diary file (max 50 characters): ");
    fgets(filename, 50, stdin);

    // Read the diary entries
    read_diary(filename);

    // Write a new diary entry
    write_diary(filename);

    return 0;
}