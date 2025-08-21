//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a music library entry
typedef struct music_library_entry {
    char *artist;
    char *title;
    char *album;
    int year;
} music_library_entry;

// Define the maximum number of entries in the music library
#define MAX_ENTRIES 100

// Define the music library
music_library_entry library[MAX_ENTRIES];

// Get the number of entries in the music library
int get_num_entries() {
    int num_entries = 0;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (library[i].artist != NULL) {
            num_entries++;
        }
    }
    return num_entries;
}

// Add an entry to the music library
void add_entry(char *artist, char *title, char *album, int year) {
    int num_entries = get_num_entries();
    if (num_entries < MAX_ENTRIES) {
        library[num_entries].artist = strdup(artist);
        library[num_entries].title = strdup(title);
        library[num_entries].album = strdup(album);
        library[num_entries].year = year;
    } else {
        printf("Error: The music library is full.\n");
    }
}

// Print the music library
void print_library() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s - %s - %d\n", library[i].artist, library[i].title, library[i].album, library[i].year);
    }
}

// Sort the music library by artist
void sort_by_artist() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(library[i].artist, library[j].artist) > 0) {
                music_library_entry temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

// Sort the music library by title
void sort_by_title() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(library[i].title, library[j].title) > 0) {
                music_library_entry temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

// Sort the music library by album
void sort_by_album() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(library[i].album, library[j].album) > 0) {
                music_library_entry temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

// Sort the music library by year
void sort_by_year() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (library[i].year > library[j].year) {
                music_library_entry temp = library[i];
                library[i] = library[j];
                library[j] = temp;
            }
        }
    }
}

// Search the music library for a given artist
void search_by_artist(char *artist) {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(library[i].artist, artist) == 0) {
            printf("%s - %s - %s - %d\n", library[i].artist, library[i].title, library[i].album, library[i].year);
        }
    }
}

// Search the music library for a given title
void search_by_title(char *title) {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(library[i].title, title) == 0) {
            printf("%s - %s - %s - %d\n", library[i].artist, library[i].title, library[i].album, library[i].year);
        }
    }
}

// Search the music library for a given album
void search_by_album(char *album) {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(library[i].album, album) == 0) {
            printf("%s - %s - %s - %d\n", library[i].artist, library[i].title, library[i].album, library[i].year);
        }
    }
}

// Search the music library for a given year
void search_by_year(int year) {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        if (library[i].year == year) {
            printf("%s - %s - %s - %d\n", library[i].artist, library[i].title, library[i].album, library[i].year);
        }
    }
}

// Free the memory allocated for the music library
void free_library() {
    int num_entries = get_num_entries();
    for (int i = 0; i < num_entries; i++) {
        free(library[i].artist);
        free(library[i].title);
        free(library[i].album);
    }
}

// Main function
int main() {
    // Add some entries to the music library
    add_entry("The Beatles", "Abbey Road", "Abbey Road", 1969);
    add_entry("The Rolling Stones", "Sticky Fingers", "Sticky Fingers", 1971);
    add_entry("Led Zeppelin", "Led Zeppelin IV", "Led Zeppelin IV", 1971);
    add_entry("Pink Floyd", "The Dark Side of the Moon", "The Dark Side of the Moon", 1973);
    add_entry("The Eagles", "Hotel California", "Hotel California", 1976);

    // Print the music library
    printf("Original Music Library:\n");
    print_library();

    // Sort the music library by artist
    sort_by_artist();
    printf("\nMusic Library Sorted by Artist:\n");
    print_library();

    // Sort the music library by title
    sort_by_title();
    printf("\nMusic Library Sorted by Title:\n");
    print_library();

    // Sort the music library by album
    sort_by_album();
    printf("\nMusic Library Sorted by Album:\n");
    print_library();

    // Sort the music library by year
    sort_by_year();
    printf("\nMusic Library Sorted by Year:\n");
    print_library();

    // Search the music library for a given artist
    printf("\nSearch Results for Artist \"The Beatles\":\n");
    search_by_artist("The Beatles");

    // Search the music library for a given title
    printf("\nSearch Results for Title \"Abbey Road\":\n");
    search_by_title("Abbey Road");

    // Search the music library for a given album
    printf("\nSearch Results for Album \"Led Zeppelin IV\":\n");
    search_by_album("Led Zeppelin IV");

    // Search the music library for a given year
    printf("\nSearch Results for Year 1971:\n");
    search_by_year(1971);

    // Free the memory allocated for the music library
    free_library();

    return 0;
}