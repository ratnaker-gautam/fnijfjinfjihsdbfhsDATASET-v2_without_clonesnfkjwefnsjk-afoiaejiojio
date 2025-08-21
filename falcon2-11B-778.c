//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>

int main()
{
    // Create a library
    struct Library
    {
        int num_of_songs;
        int num_of_albums;
        int num_of_artists;
    } library;

    // Initialize library variables
    library.num_of_songs = 0;
    library.num_of_albums = 0;
    library.num_of_artists = 0;

    // Read the music library data from a file
    FILE *fp = fopen("library.txt", "r");
    if (fp == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Read each line of the file
    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        // Check if the line is a song, album, or artist
        if (strncmp(line, "Song:", 5) == 0)
        {
            // Increase the number of songs in the library
            library.num_of_songs++;
        }
        else if (strncmp(line, "Album:", 6) == 0)
        {
            // Increase the number of albums in the library
            library.num_of_albums++;
        }
        else if (strncmp(line, "Artist:", 7) == 0)
        {
            // Increase the number of artists in the library
            library.num_of_artists++;
        }
    }

    // Close the file
    fclose(fp);

    // Print the library summary
    printf("Number of songs: %d\n", library.num_of_songs);
    printf("Number of albums: %d\n", library.num_of_albums);
    printf("Number of artists: %d\n", library.num_of_artists);

    return 0;
}