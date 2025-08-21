//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a sick macro to sprinkle some humor into our metadata extraction
#define LAUGH_OUT_LOUD "ROFL"

// Create a struct to hold our precious metadata
typedef struct {
    char *title;
    char *artist;
    char *album;
    int year;
    int track_number;
} Metadata;

// Declare a function to extract metadata using C's funky file I/O
Metadata extract_metadata(char *filename) {
    FILE *file = fopen(filename, "r");  // Open the file for reading, like a nosy neighbor

    if (file == NULL) {  // Check if the file opened successfully, or else we're in a pickle
        fprintf(stderr, "Oops! Could not open the file %s. Are you sure it's there?\n", filename);
        exit(1);  // Exit with an error code, like a dramatic diva
    }

    char line[1024];  // Declare a buffer to hold each line of the metadata, big enough for even the most verbose tags
    Metadata metadata;  // Initialize our metadata struct, ready to fill it with juicy goodness

    while (fgets(line, sizeof(line), file)) {  // Loop through each line of the file, like a meticulous detective
        if (strstr(line, "Title: ")) {  // Check if the line contains the title, like a treasure hunter seeking gold
            metadata.title = strdup(line + 7);  // Extract the title and store it in our struct, using strdup() to make a copy
        } else if (strstr(line, "Artist: ")) {  // Check if the line contains the artist, like a music fan spotting their idol
            metadata.artist = strdup(line + 8);  // Extract the artist and store it in our struct, again using strdup() for safety
        } else if (strstr(line, "Album: ")) {  // Check if the line contains the album, like a collector searching for a rare vinyl
            metadata.album = strdup(line + 7);  // Extract the album and store it in our struct, still using strdup() like a trusty sidekick
        } else if (strstr(line, "Year: ")) {  // Check if the line contains the year, like a historian digging for ancient artifacts
            metadata.year = atoi(line + 6);  // Extract the year and store it in our struct, using atoi() to convert it to an integer
        } else if (strstr(line, "Track: ")) {  // Check if the line contains the track number, like a DJ cueing up the next song
            metadata.track_number = atoi(line + 7);  // Extract the track number and store it in our struct, using atoi() again for the conversion magic
        }
    }

    fclose(file);  // Close the file, like a responsible citizen returning a borrowed book

    return metadata;  // Return the extracted metadata, like a proud parent showing off their newborn baby
}

int main() {
    char filename[] = "metadata.txt";  // Declare the filename, like a secret agent on a mission

    Metadata metadata = extract_metadata(filename);  // Extract the metadata using our fancy function, like a magician pulling a rabbit out of a hat

    // Now, let's have some fun and display the metadata with a dash of humor
    printf("Title: %s\n", metadata.title ? metadata.title : LAUGH_OUT_LOUD);  // Print the title, or "ROFL" if it's missing, for some comedic effect
    printf("Artist: %s\n", metadata.artist ? metadata.artist : LAUGH_OUT_LOUD);  // Print the artist, or "ROFL" if it's missing, keeping the laughter alive
    printf("Album: %s\n", metadata.album ? metadata.album : LAUGH_OUT_LOUD);  // Print the album, or "ROFL" if it's missing, for maximum amusement
    printf("Year: %d\n", metadata.year ? metadata.year : -1);  // Print the year, or -1 if it's missing, just for kicks
    printf("Track Number: %d\n", metadata.track_number ? metadata.track_number : -1);  // Print the track number, or -1 if it's missing, for a little bit of suspense

    free(metadata.title);  // Free the allocated memory for the title, like a responsible citizen returning a rental car
    free(metadata.artist);  // Free the allocated memory for the artist, like a generous donor giving away their mansion
    free(metadata.album);  // Free the allocated memory for the album, like a minimalist getting rid of excess baggage

    return 0;  // Exit the program with style, like a rockstar leaving the stage
}