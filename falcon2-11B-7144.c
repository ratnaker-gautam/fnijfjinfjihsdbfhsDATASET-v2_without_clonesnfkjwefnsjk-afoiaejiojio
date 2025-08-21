//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_PHONE_LEN 15

typedef struct phone_book_entry {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} PhoneBookEntry;

typedef struct phone_book {
    PhoneBookEntry entries[100];
    int num_entries;
} PhoneBook;

int main(int argc, char *argv[]) {
    // Create an empty phone book
    PhoneBook book;
    book.num_entries = 0;

    // Open the input file
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        return 1;
    }

    // Read each line from the input file
    char line[MAX_NAME_LEN + 1];
    while (fgets(line, sizeof(line), input_file)) {
        // Trim the newline character
        line[strcspn(line, "\n")] = '\0';

        // Split the line into name and phone number
        char *name_delimiter = strchr(line, ':');
        if (name_delimiter == NULL) {
            fprintf(stderr, "Invalid entry in input file.\n");
            continue;
        }

        // Remove the delimiter from the line
        name_delimiter[0] = '\0';

        // Copy the name and phone number into a phone book entry
        strncpy(book.entries[book.num_entries].name, line, name_delimiter - line);
        book.entries[book.num_entries].name[name_delimiter - line] = '\0';
        strncpy(book.entries[book.num_entries].phone, name_delimiter + 1, MAX_PHONE_LEN);
        book.entries[book.num_entries].phone[MAX_PHONE_LEN - 1] = '\0';
        book.num_entries++;
    }

    // Close the input file
    fclose(input_file);

    // Print the contents of the phone book to the console
    for (int i = 0; i < book.num_entries; i++) {
        printf("%s (%s)\n", book.entries[i].name, book.entries[i].phone);
    }

    return 0;
}