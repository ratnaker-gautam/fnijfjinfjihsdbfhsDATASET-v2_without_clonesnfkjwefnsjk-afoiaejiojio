//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds style:
// - Use short variable names
// - Use lots of parentheses
// - Indent with 8 spaces

int main(int argc, char **argv)
{
  // Check for arguments
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file
  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  // Read the file into a buffer
  char *buffer = NULL;
  size_t bufsize = 0;
  if (getline(&buffer, &bufsize, fp) == -1) {
    perror("getline");
    fclose(fp);
    return EXIT_FAILURE;
  }

  // Close the file
  fclose(fp);

  // Tokenize the buffer
  char *tokens[1024];
  int num_tokens = 0;
  char *token = strtok(buffer, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  // Count the number of occurrences of each token
  int counts[1024];
  memset(counts, 0, sizeof(counts));
  for (int i = 0; i < num_tokens; i++) {
    counts[i]++;
  }

  // Print the tokens and their counts
  for (int i = 0; i < num_tokens; i++) {
    printf("%s: %d\n", tokens[i], counts[i]);
  }

  // Free the buffer
  free(buffer);

  return EXIT_SUCCESS;
}