//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: irregular
// C Metadata Extractor Example
// A program to extract metadata from a file.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a file.
void extract_metadata(char *filename) {
  // Open the file.
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  // Read the file header.
  unsigned char header[1024];
  fread(header, sizeof(header), 1, file);

  // Extract the metadata.
  char *title;
  char *artist;
  char *album;
  char *year;
  char *track;
  char *genre;
  int bitrate;
  int length;

  // Find the title.
  title = strstr(header, "Title: ");
  if (title != NULL) {
    title += strlen("Title: ");
    title = strtok(title, "\n");
  }

  // Find the artist.
  artist = strstr(header, "Artist: ");
  if (artist != NULL) {
    artist += strlen("Artist: ");
    artist = strtok(artist, "\n");
  }

  // Find the album.
  album = strstr(header, "Album: ");
  if (album != NULL) {
    album += strlen("Album: ");
    album = strtok(album, "\n");
  }

  // Find the year.
  year = strstr(header, "Year: ");
  if (year != NULL) {
    year += strlen("Year: ");
    year = strtok(year, "\n");
  }

  // Find the track.
  track = strstr(header, "Track: ");
  if (track != NULL) {
    track += strlen("Track: ");
    track = strtok(track, "\n");
  }

  // Find the genre.
  genre = strstr(header, "Genre: ");
  if (genre != NULL) {
    genre += strlen("Genre: ");
    genre = strtok(genre, "\n");
  }

  // Find the bitrate.
  bitrate = strstr(header, "Bitrate: ");
  if (bitrate != NULL) {
    bitrate += strlen("Bitrate: ");
    bitrate = atoi(bitrate);
  }

  // Find the length.
  length = strstr(header, "Length: ");
  if (length != NULL) {
    length += strlen("Length: ");
    length = atoi(length);
  }

  // Close the file.
  fclose(file);

  // Print the metadata.
  printf("Title: %s\n", title);
  printf("Artist: %s\n", artist);
  printf("Album: %s\n", album);
  printf("Year: %s\n", year);
  printf("Track: %s\n", track);
  printf("Genre: %s\n", genre);
  printf("Bitrate: %d\n", bitrate);
  printf("Length: %d\n", length);
}

// Main function.
int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Extract the metadata from the file.
  extract_metadata(argv[1]);

  return 0;
}