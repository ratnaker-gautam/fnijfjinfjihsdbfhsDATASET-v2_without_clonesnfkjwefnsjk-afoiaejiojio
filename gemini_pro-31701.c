//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Read the input text from stdin
  char *input = malloc(1024);
  if (input == NULL) {
    fprintf(stderr, "Error allocating memory for input text.\n");
    return 1;
  }
  fgets(input, 1024, stdin);

  // Convert the input text to lowercase
  int i;
  for (i = 0; i < strlen(input); i++) {
    input[i] = tolower(input[i]);
  }

  // Remove all punctuation from the input text
  char *punc = ".,!?:;\"()[]{}<>";
  for (i = 0; i < strlen(punc); i++) {
    char *ptr = strchr(input, punc[i]);
    while (ptr != NULL) {
      *ptr = ' ';
      ptr = strchr(ptr + 1, punc[i]);
    }
  }

  // Split the input text into words
  char **words = malloc(1024 * sizeof(char *));
  if (words == NULL) {
    fprintf(stderr, "Error allocating memory for words.\n");
    return 1;
  }
  int num_words = 0;
  char *word = strtok(input, " ");
  while (word != NULL) {
    words[num_words] = word;
    num_words++;
    word = strtok(NULL, " ");
  }

  // Sort the words in alphabetical order
  qsort(words, num_words, sizeof(char *), strcmp);

  // Print the sorted words to stdout
  for (i = 0; i < num_words; i++) {
    printf("%s\n", words[i]);
  }

  // Free the allocated memory
  free(input);
  free(words);

  return 0;
}