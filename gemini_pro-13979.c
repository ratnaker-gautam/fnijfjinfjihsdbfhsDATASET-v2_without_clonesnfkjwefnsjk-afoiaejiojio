//GEMINI-pro DATASET v1.0 Category: File handling ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Open a file for reading.
  FILE *file = fopen("input.txt", "r");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Read the file contents into a buffer.
  char buffer[1024];
  size_t bytes_read = fread(buffer, 1, sizeof(buffer), file);
  if (bytes_read == 0) {
    perror("Error reading file");
    fclose(file);
    return EXIT_FAILURE;
  }

  // Close the file.
  fclose(file);

  // Convert the buffer to a string.
  char *string = malloc(bytes_read + 1);
  if (string == NULL) {
    perror("Error allocating memory");
    return EXIT_FAILURE;
  }
  memcpy(string, buffer, bytes_read);
  string[bytes_read] = '\0';

  // Tokenize the string into words.
  char *words[100];
  int num_words = 0;
  char *token = strtok(string, " ");
  while (token != NULL) {
    words[num_words++] = token;
    token = strtok(NULL, " ");
  }

  // Count the number of occurrences of each word.
  int counts[num_words];
  for (int i = 0; i < num_words; i++) {
    counts[i] = 0;
  }
  for (int i = 0; i < num_words; i++) {
    for (int j = 0; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        counts[i]++;
      }
    }
  }

  // Print the words and their counts.
  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", words[i], counts[i]);
  }

  // Free the allocated memory.
  free(string);

  return EXIT_SUCCESS;
}