//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: innovative
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct Word
{
  char word[MAX_WORDS];
  int frequency;
} Word;

Word words[MAX_WORDS];

void initializeWords()
{
  for (int i = 0; i < MAX_WORDS; i++)
  {
    words[i].word[0] = '\0';
    words[i].frequency = 0;
  }
}

int main()
{
  initializeWords();

  // Simulate typing speed test
  printf("Start typing. Press Ctrl-C to quit.\n");

  char character;
  int wordsTyped = 0;
  clock_t start, end;

  start = clock();

  // Loop until user presses Ctrl-C
  while ((character = getchar()) != '\0')
  {
    // Check if character is a word separator
    if (character == ' ' || character == '.' || character == ',' || character == '!')
    {
      end = clock();

      // Calculate time taken for word
      int timeTaken = end - start;

      // Increment word frequency
      words[wordsTyped].frequency++;

      // Store the word
      strcpy(words[wordsTyped].word, "");

      // Increment number of words typed
      wordsTyped++;

      start = clock();
    }

    // Add character to the word
    strcat(words[wordsTyped].word, character);
  }

  end = clock();

  // Calculate time taken for final word
  int finalTimeTaken = end - start;

  // Print results
  printf("Number of words typed: %d\n", wordsTyped);
  printf("Time taken: %d seconds\n", finalTimeTaken);
  printf("Words per second: %.2f\n", (double)wordsTyped / finalTimeTaken);

  return 0;
}