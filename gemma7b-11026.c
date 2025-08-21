//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void extract_metadata(char *filename) {
  FILE *fp;
  char line[1024];
  char artist[256];
  char title[256];
  char album[256];
  char year[16];

  fp = fopen(filename, "r");
  if (fp == NULL) {
    return;
  }

  // Skip comments and empty lines
  while (fgets(line, 1024, fp) != NULL) {
    if (line[0] == '#' || line[0] == '\n') {
      continue;
    }
  }

  // Extract artist, title, album, and year
  while (fgets(line, 1024, fp) != NULL) {
    if (strstr(line, "Artist:") != NULL) {
      artist[0] = '\0';
      sscanf(line, "Artist: %s", artist);
    } else if (strstr(line, "Title:") != NULL) {
      title[0] = '\0';
      sscanf(line, "Title: %s", title);
    } else if (strstr(line, "Album:") != NULL) {
      album[0] = '\0';
      sscanf(line, "Album: %s", album);
    } else if (strstr(line, "Year:") != NULL) {
      year[0] = '\0';
      sscanf(line, "Year: %d", year);
    }
  }

  // Print extracted metadata
  printf("Artist: %s\n", artist);
  printf("Title: %s\n", title);
  printf("Album: %s\n", album);
  printf("Year: %s\n", year);

  fclose(fp);
}

int main() {
  extract_metadata("song.mp3");
  return 0;
}