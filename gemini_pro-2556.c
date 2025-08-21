//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024 * 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error: unable to open file %s\n", argv[1]);
    return 1;
  }

  // Read the file into a buffer
  char *buffer = malloc(MAX_FILE_SIZE);
  if (buffer == NULL) {
    printf("Error: unable to allocate memory for file buffer\n");
    fclose(fp);
    return 1;
  }

  if (fread(buffer, 1, MAX_FILE_SIZE, fp) < 0) {
    printf("Error: unable to read from file %s\n", argv[1]);
    fclose(fp);
    free(buffer);
    return 1;
  }

  fclose(fp);

  // Tokenize the file into words
  char *delim = " ,;.\"?!-:()[]{}<>";
  char *token = strtok(buffer, delim);
  while (token != NULL) {
    // Remove punctuation from the token
    char *punct = strpbrk(token, delim);
    if (punct != NULL) {
      *punct = '\0';
    }

    // Convert the token to lowercase
    for (char *c = token; *c != '\0'; c++) {
      *c = tolower(*c);
    }

    // Print the token
    printf("%s\n", token);

    // Get the next token
    token = strtok(NULL, delim);
  }

  free(buffer);

  return 0;
}