//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

#define PASSWORD "supersecret"

struct entry {
    char date[20];
    char description[100];
    int password;
};

int main() {
    struct entry entry;
    char password[20];

    // Initialize the entry struct
    strcpy(entry.date, "");
    strcpy(entry.description, "");
    entry.password = 0;

    // Get the password from the user
    printf("Enter your password: ");
    fgets(password, 20, stdin);

    // Check if the password is correct
    if (strcmp(password, PASSWORD) == 0) {
        // Display the diary entries
        printf("Here are your diary entries:\n");
        display_entries();
    } else {
        printf("Incorrect password! Try again:\n");
        return 1;
    }

    // Add a new entry
    printf("Add a new entry: ");
    fgets(entry.description, 100, stdin);
    strcpy(entry.date, ctime(&entry.date));
    entry.password = 1;

    // Save the entry to a file
    write_entry(entry);

    return 0;
}

void display_entries() {
    struct entry entry;

    // Read the entries from the file
    read_entries(entry);

    // Print the entries
    printf("Date       | Description\n");
    printf("----------|-----------------\n");
    for (int i = 0; i < 5; i++) {
        printf("%s | %s\n", entry.date, entry.description);
    }
}

void write_entry(struct entry entry) {
    // Open the file in write mode
    FILE *file = fopen("diary.txt", "w");

    // Write the entry to the file
    fprintf(file, "%s | %s\n", entry.date, entry.description);

    // Close the file
    fclose(file);
}

void read_entries(struct entry entry) {
    // Open the file in read mode
    FILE *file = fopen("diary.txt", "r");

    // Read the entries from the file
    while (fgets(entry.date, 20, file) != NULL) {
        if (fgets(entry.description, 100, file) != NULL) {
            entry.password = 1;
        }
    }

    // Close the file
    fclose(file);
}