//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <string.h>

void word_frequency(char *text)
{
  char *word = NULL;
  int word_count = 0;
  int i = 0;
  char **word_list = NULL;

  // Allocate memory for the word list
  word_list = malloc(100 * sizeof(char *));

  // Tokenize the text
  word = strtok(text, " ");

  // Loop over the tokens
  while (word)
  {
    // Add the word to the list
    word_list[word_count] = strdup(word);
    word_count++;

    // Get the next token
    word = strtok(NULL, " ");
  }

  // Calculate the word frequency
  for (i = 0; i < word_count; i++)
  {
    int frequency = 0;
    for (int j = 0; j < word_count; j++)
    {
      if (strcmp(word_list[i], word_list[j]) == 0)
      {
        frequency++;
      }
    }

    // Print the word and its frequency
    printf("%s: %d\n", word_list[i], frequency);
  }

  // Free the memory
  free(word_list);
}

int main()
{
  char text[] = "This is a sample text. It has many words. Some words are repeated. The repeated words are the most common words in the text.";

  word_frequency(text);

  return 0;
}