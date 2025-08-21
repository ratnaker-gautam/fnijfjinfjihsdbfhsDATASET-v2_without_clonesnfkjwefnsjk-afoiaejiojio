//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define structure for phone book entry
typedef struct {
    char name[50];
    char phone[15];
} entry;

// Function to compare names (for sorting)
int compare_names(const void *a, const void *b) {
    entry *entry_a = (entry *)a;
    entry *entry_b = (entry *)b;
    
    return strcasecmp(entry_a->name, entry_b->name);
}

// Function to compare phone numbers (for searching)
int compare_phones(const void *a, const void *b) {
    entry *entry_a = (entry *)a;
    entry *entry_b = (entry *)b;
    
    return strcasecmp(entry_a->phone, entry_b->phone);
}

// Function to print phone book entries
void print_entries(entry *entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].phone);
    }
}

// Main function
int main() {
    // Initialize phone book with some entries
    entry entries[] = {
        {"Alice", "555-1234"},
        {"Bob", "555-5678"},
        {"Charlie", "555-9012"},
        {"David", "555-3456"},
        {"Eve", "555-7890"}
    };
    int num_entries = sizeof(entries) / sizeof(entries[0]);
    
    // Sort phone book by name
    qsort(entries, num_entries, sizeof(entry), compare_names);
    
    // Print sorted phone book
    printf("Sorted by name:\n");
    print_entries(entries, num_entries);
    
    // Search for a phone number
    char search_name[] = "Bob";
    int search_index = -1;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, search_name) == 0) {
            search_index = i;
            break;
        }
    }
    if (search_index!= -1) {
        printf("\nFound %s at index %d:\n", search_name, search_index);
        print_entries(entries, num_entries);
    } else {
        printf("\n%s not found.\n", search_name);
    }
    
    return 0;
}