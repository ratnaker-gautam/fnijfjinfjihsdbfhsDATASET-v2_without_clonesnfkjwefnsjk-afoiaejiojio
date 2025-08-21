//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the metadata structure
typedef struct metadata {
  char *title;
  char *artist;
  char *album;
  char *year;
  char *track;
  char *genre;
} metadata_t;

// Function to extract metadata from a file
metadata_t *extract_metadata(char *filename) {
  // Open the file
  FILE *fp = fopen(filename, "rb");
  if (fp == NULL) {
    return NULL;
  }

  // Read the first 1024 bytes of the file
  char buffer[1024];
  size_t bytes_read = fread(buffer, 1, 1024, fp);
  if (bytes_read != 1024) {
    fclose(fp);
    return NULL;
  }

  // Parse the metadata
  metadata_t *metadata = malloc(sizeof(metadata_t));
  metadata->title = NULL;
  metadata->artist = NULL;
  metadata->album = NULL;
  metadata->year = NULL;
  metadata->track = NULL;
  metadata->genre = NULL;

  // Parse the title
  char *title_start = strstr(buffer, "title=");
  if (title_start != NULL) {
    char *title_end = strchr(title_start, ';');
    if (title_end != NULL) {
      metadata->title = malloc(title_end - title_start);
      strncpy(metadata->title, title_start + 6, title_end - title_start - 6);
    }
  }

  // Parse the artist
  char *artist_start = strstr(buffer, "artist=");
  if (artist_start != NULL) {
    char *artist_end = strchr(artist_start, ';');
    if (artist_end != NULL) {
      metadata->artist = malloc(artist_end - artist_start);
      strncpy(metadata->artist, artist_start + 7, artist_end - artist_start - 7);
    }
  }

  // Parse the album
  char *album_start = strstr(buffer, "album=");
  if (album_start != NULL) {
    char *album_end = strchr(album_start, ';');
    if (album_end != NULL) {
      metadata->album = malloc(album_end - album_start);
      strncpy(metadata->album, album_start + 6, album_end - album_start - 6);
    }
  }

  // Parse the year
  char *year_start = strstr(buffer, "year=");
  if (year_start != NULL) {
    char *year_end = strchr(year_start, ';');
    if (year_end != NULL) {
      metadata->year = malloc(year_end - year_start);
      strncpy(metadata->year, year_start + 5, year_end - year_start - 5);
    }
  }

  // Parse the track
  char *track_start = strstr(buffer, "track=");
  if (track_start != NULL) {
    char *track_end = strchr(track_start, ';');
    if (track_end != NULL) {
      metadata->track = malloc(track_end - track_start);
      strncpy(metadata->track, track_start + 6, track_end - track_start - 6);
    }
  }

  // Parse the genre
  char *genre_start = strstr(buffer, "genre=");
  if (genre_start != NULL) {
    char *genre_end = strchr(genre_start, ';');
    if (genre_end != NULL) {
      metadata->genre = malloc(genre_end - genre_start);
      strncpy(metadata->genre, genre_start + 6, genre_end - genre_start - 6);
    }
  }

  // Close the file
  fclose(fp);

  // Return the metadata
  return metadata;
}

// Function to print metadata
void print_metadata(metadata_t *metadata) {
  printf("Title: %s\n", metadata->title);
  printf("Artist: %s\n", metadata->artist);
  printf("Album: %s\n", metadata->album);
  printf("Year: %s\n", metadata->year);
  printf("Track: %s\n", metadata->track);
  printf("Genre: %s\n", metadata->genre);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified a filename
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Extract metadata from the file
  metadata_t *metadata = extract_metadata(argv[1]);
  if (metadata == NULL) {
    printf("Error: could not extract metadata from file\n");
    return 1;
  }

  // Print the metadata
  print_metadata(metadata);

  // Free the metadata
  free(metadata->title);
  free(metadata->artist);
  free(metadata->album);
  free(metadata->year);
  free(metadata->track);
  free(metadata->genre);
  free(metadata);

  return 0;
}