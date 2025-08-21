//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct ResumeEntry {
    char *name;
    char *address;
    char *phone_number;
    char *email_address;
} ResumeEntry;

int main() {
    char buffer[MAX_BUFFER_SIZE];
    ResumeEntry *entries = NULL;
    int num_entries = 0;

    // Read the resume text from the user
    printf("Enter the resume text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Parse the resume text and extract the entries
    char *entry_start = strstr(buffer, "Name:");
    while (entry_start) {
        // Allocate memory for the entry
        entries = realloc(entries, (num_entries + 1) * sizeof(ResumeEntry));
        entries[num_entries].name = strdup(entry_start + 5);

        // Extract the address, phone number, and email address
        entry_start = strstr(entry_start, "Address:");
        entries[num_entries].address = strdup(entry_start + 8);

        entry_start = strstr(entry_start, "Phone Number:");
        entries[num_entries].phone_number = strdup(entry_start + 12);

        entry_start = strstr(entry_start, "Email Address:");
        entries[num_entries].email_address = strdup(entry_start + 14);

        num_entries++;
    }

    // Print the entries
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s\n", entries[i].name);
        printf("Address: %s\n", entries[i].address);
        printf("Phone Number: %s\n", entries[i].phone_number);
        printf("Email Address: %s\n", entries[i].email_address);
        printf("\n");
    }

    // Free the memory allocated for the entries
    for (int i = 0; i < num_entries; i++) {
        free(entries[i].name);
        free(entries[i].address);
        free(entries[i].phone_number);
        free(entries[i].email_address);
    }

    free(entries);

    return 0;
}