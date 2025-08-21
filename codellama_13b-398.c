//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: shocked
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>

  // Define a structure to hold metadata information
  typedef struct {
    char title[256];
    char author[256];
    char genre[256];
    int year;
    int rating;
  } Metadata;

  // Define a function to parse the metadata from a string
  Metadata parseMetadata(char* metadata) {
    Metadata result;
    strcpy(result.title, "Unknown");
    strcpy(result.author, "Unknown");
    strcpy(result.genre, "Unknown");
    result.year = 0;
    result.rating = 0;

    char* token = strtok(metadata, ",");
    while (token != NULL) {
      if (strcmp(token, "title") == 0) {
        token = strtok(NULL, ",");
        strcpy(result.title, token);
      } else if (strcmp(token, "author") == 0) {
        token = strtok(NULL, ",");
        strcpy(result.author, token);
      } else if (strcmp(token, "genre") == 0) {
        token = strtok(NULL, ",");
        strcpy(result.genre, token);
      } else if (strcmp(token, "year") == 0) {
        token = strtok(NULL, ",");
        result.year = atoi(token);
      } else if (strcmp(token, "rating") == 0) {
        token = strtok(NULL, ",");
        result.rating = atoi(token);
      }
      token = strtok(NULL, ",");
    }

    return result;
  }

  int main() {
    // Example metadata string
    char* metadata = "title=The C Programming Language,author=Kernighan, Brian W.,genre=Computer Science,year=2019,rating=5";

    // Parse the metadata from the string
    Metadata result = parseMetadata(metadata);

    // Print the parsed metadata
    printf("Title: %s\nAuthor: %s\nGenre: %s\nYear: %d\nRating: %d\n", result.title, result.author, result.genre, result.year, result.rating);

    return 0;
  }