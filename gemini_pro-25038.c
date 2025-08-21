//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's trusty sidekick, Watson
struct Watson {
    char *name;
    char *description;
};

// The infamous Moriarty's henchmen, the Thugs
struct Thug {
    char *name;
    char *weapon;
};

// Irene Adler, the woman who outwitted Sherlock
struct Irene {
    char *name;
    char *secret;
};

// The Music Library's collection of records
struct Record {
    char *title;
    char *artist;
    int year;
    struct Watson *watson;
    struct Thug *thug;
    struct Irene *irene;
};

// The Music Library itself
struct Library {
    char *name;
    int num_records;
    struct Record *records;
};

// Function to create a new record
struct Record *create_record(char *title, char *artist, int year, struct Watson *watson, struct Thug *thug, struct Irene *irene) {
    struct Record *record = malloc(sizeof(struct Record));
    record->title = strdup(title);
    record->artist = strdup(artist);
    record->year = year;
    record->watson = watson;
    record->thug = thug;
    record->irene = irene;
    return record;
}

// Function to create a new library
struct Library *create_library(char *name) {
    struct Library *library = malloc(sizeof(struct Library));
    library->name = strdup(name);
    library->num_records = 0;
    library->records = NULL;
    return library;
}

// Function to add a record to a library
void add_record(struct Library *library, struct Record *record) {
    library->num_records++;
    library->records = realloc(library->records, library->num_records * sizeof(struct Record));
    library->records[library->num_records - 1] = *record;
}

// Function to print the records in a library
void print_records(struct Library *library) {
    for (int i = 0; i < library->num_records; i++) {
        printf("%s by %s (%d)\n", library->records[i].title, library->records[i].artist, library->records[i].year);
    }
}

// Main function
int main() {
    // Create Sherlock, Watson, and Irene
    struct Watson watson = {"Watson", "Sherlock's trusty sidekick"};
    struct Thug thug = {"Moriarty", "Knife"};
    struct Irene irene = {"Irene Adler", "The woman who outwitted Sherlock"};

    // Create a record for "The Hound of the Baskervilles"
    struct Record hound = {"The Hound of the Baskervilles", "Arthur Conan Doyle", 1902, &watson, &thug, &irene};

    // Create a library called "221B Baker Street"
    struct Library library = {"221B Baker Street", 1, &hound};

    // Print the records in the library
    print_records(&library);

    return 0;
}