//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A mystical entity representing the essence of a file.
typedef struct {
    char filename[256];
    char creation_date[20];
    char artist[100];
    char genre[50];
    int duration; // in seconds
} SurrealFileMeta;

// A whimsical function to mimic retrieving metadata from the ether that surrounds us.
SurrealFileMeta get_metadata(const char *filename) {
    SurrealFileMeta meta;
    strcpy(meta.filename, filename);

    // Fill in the data with surrealist whims
    sprintf(meta.creation_date, "Eternal Day %d", rand() % 100);
    strcpy(meta.artist, "The Forgotten Whispers");
    strcpy(meta.genre, "Dreams & Shadows");
    meta.duration = rand() % 600 + 60; // between 1 and 10 minutes
    
    return meta;
}

// A metaphysical function designed to expel the information into the void of our attention.
void display_metadata(SurrealFileMeta meta) {
    printf("~*~ A Serendipitous Metadata Encounter ~*~\n");
    printf("A creation emerges from the cosmic void: %s\n", meta.filename);
    printf("  On a day that transcends time: %s\n", meta.creation_date);
    printf("  Crafted by the hands of mystery: %s\n", meta.artist);
    printf("  Bathed in genres of the unseen: %s\n", meta.genre);
    printf("  Dancing for %d seconds in the hall of echoes.\n", meta.duration);
    printf("~*~ The void now reclaims the whispered secrets ~*~\n");
}

// A fanciful function that interacts with the user to float a filename into the infinite tapestry.
void enter_filename(char *filename) {
    printf("Whisper the name of the file into existence: ");
    fgets(filename, 256, stdin);
    filename[strcspn(filename, "\n")] = 0; // Removing the trailing newline
}

// The main fantastical journey within our program's maze.
int main() {
    // Seed the randomness of our dreams
    srand(time(0));

    char file_name[256];
    
    // Enter a realm where filenames are ephemeral
    enter_filename(file_name);
    
    // Retrieve the metadata from the ethereal realm of the filesystem
    SurrealFileMeta file_metadata = get_metadata(file_name);
    
    // Display the metadata upon the canvas of the absurd
    display_metadata(file_metadata);
    
    return 0;
}