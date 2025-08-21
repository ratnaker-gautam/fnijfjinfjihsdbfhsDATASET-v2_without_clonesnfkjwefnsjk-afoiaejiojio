//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: curious
// Embark on a linguistic voyage with this curious sentiment analysis tool!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our trusty sentiment lexicon:
typedef struct {
  char *word;
  int score;
} LexiconEntry;

// Unveil the lexicon's secrets:
LexiconEntry lexicon[] = {
  {"amazing", 5}, {"great", 4}, {"good", 3},
  {"bad", -3}, {"terrible", -5}, {"awful", -5}
};

int main(void) {
  // Summon the text to be analyzed:
  char text[1024];
  printf("Enter the enigmatic text you wish to decipher:\n");
  fgets(text, sizeof(text), stdin);

  // Dissect the text into individual words:
  char *words[100];
  int num_words = 0;
  char *word = strtok(text, " .,;?!");
  while (word != NULL) {
    words[num_words++] = word;
    word = strtok(NULL, " .,;?!");
  }

  // Embark on a lexical adventure:
  int sentiment = 0;
  for (int i = 0; i < num_words; i++) {
    for (int j = 0; j < sizeof(lexicon) / sizeof(LexiconEntry); j++) {
      if (strcmp(words[i], lexicon[j].word) == 0) {
        sentiment += lexicon[j].score;
        break;
      }
    }
  }

  // Reveal the hidden sentiment:
  printf("\nBehold! The sentiment of the text is:\n");
  if (sentiment > 0) {
    printf("A joyous painting, radiant with positivity!\n");
  } else if (sentiment == 0) {
    printf("A neutral canvas, devoid of strong emotions.\n");
  } else {
    printf("A somber symphony, steeped in negativity.\n");
  }

  return 0;
}