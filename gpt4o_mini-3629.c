//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define FILE_NAME "address_book.txt"

// Structure to hold address book entries
typedef struct {
    char name[NAME_LENGTH];
    char address[100];
    char phone[15];
} Entry;

// Function prototypes
void add_entry(Entry *entries, int *count);
void list_entries(const Entry *entries, int count);
void save_to_file(const Entry *entries, int count);
void load_from_file(Entry *entries, int *count);
void clear_buffer();

int main() {
    Entry entries[MAX_ENTRIES];
    int count = 0;
    int choice;

    // Load existing entries from file if it exists
    load_from_file(entries, &count);

    while (1) {
        printf("\nAddress Book\n");
        printf("1. Add Entry\n");
        printf("2. List Entries\n");
        printf("3. Save & Exit\n");
        printf("4. Exit Without Saving\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        clear_buffer();  // Clear the input buffer

        switch (choice) {
            case 1:
                add_entry(entries, &count);
                break;
            case 2:
                list_entries(entries, count);
                break;
            case 3:
                save_to_file(entries, count);
                printf("Entries saved successfully. Exiting...\n");
                return 0;
            case 4:
                printf("Exiting without saving.\n");
                return 0;
            default:
                printf("Invalid choice. Please select again.\n");
        }
    }
}

void add_entry(Entry *entries, int *count) {
    if (*count < MAX_ENTRIES) {
        printf("Enter name: ");
        fgets(entries[*count].name, NAME_LENGTH, stdin);
        entries[*count].name[strcspn(entries[*count].name, "\n")] = 0; // Remove newline

        printf("Enter address: ");
        fgets(entries[*count].address, sizeof(entries[*count].address), stdin);
        entries[*count].address[strcspn(entries[*count].address, "\n")] = 0; // Remove newline

        printf("Enter phone: ");
        fgets(entries[*count].phone, sizeof(entries[*count].phone), stdin);
        entries[*count].phone[strcspn(entries[*count].phone, "\n")] = 0; // Remove newline

        (*count)++;
        printf("Entry added successfully!\n");
    } else {
        printf("Address book is full. Cannot add more entries.\n");
    }
}

void list_entries(const Entry *entries, int count) {
    if (count == 0) {
        printf("No entries found.\n");
        return;
    }
    
    printf("\nAddress Book Entries:\n");
    for (int i = 0; i < count; ++i) {
        printf("Entry %d:\n", i + 1);
        printf("  Name: %s\n", entries[i].name);
        printf("  Address: %s\n", entries[i].address);
        printf("  Phone: %s\n", entries[i].phone);
    }
}

void save_to_file(const Entry *entries, int count) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; ++i) {
        fprintf(file, "%s\n%s\n%s\n", entries[i].name, entries[i].address, entries[i].phone);
    }

    fclose(file);
}

void load_from_file(Entry *entries, int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        return; // File may not exist yet, nothing to load
    }

    while (fscanf(file, "%49[^\n]\n%99[^\n]\n%14[^\n]\n", entries[*count].name, entries[*count].address, entries[*count].phone) == 3) {
        (*count)++;
        if (*count >= MAX_ENTRIES) break; // Prevent overflow
    }

    fclose(file);
}

void clear_buffer() {
    while (getchar() != '\n'); // Clear the input stream
}