//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>

void parse_resume(char *resume) {
  char **words = NULL;
  int num_words = 0;

  // Split the resume into words
  words = split_resume(resume);

  // Count the number of words
  num_words = count_words(words);

  // Print the number of words
  printf("Number of words: %d\n", num_words);

  // Free the memory allocated for words
  free(words);
}

void split_resume(char *resume) {
  char *word_ptr = strtok(resume, " ");

  char **words = malloc(sizeof(char *) * 10);

  int i = 0;
  while (word_ptr) {
    words[i++] = strdup(word_ptr);
    word_ptr = strtok(NULL, " ");
  }

  return words;
}

int count_words(char **words) {
  int num_words = 0;

  for (int i = 0; words[i] != NULL; i++) {
    num_words++;
  }

  return num_words;
}

int main() {
  char *resume = "John Doe\n123 Main St\nNew York, NY 10001\n(123) 456-7890\n\nSummary\nHighly motivated and experienced professional with a strong background in software engineering.\n\nSkills\nJava, Python, C++, SQL, NoSQL";

  parse_resume(resume);

  return 0;
}