//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *word;
  int sentiment;
} word_sentiment;

word_sentiment words[] = {
  { "love", 1 },
  { "hate", -1 },
  { "good", 1 },
  { "bad", -1 },
  { "happy", 1 },
  { "sad", -1 },
  { "beautiful", 1 },
  { "ugly", -1 },
  { "delicious", 1 },
  { "disgusting", -1 },
  { "amazing", 1 },
  { "terrible", -1 },
  { "wonderful", 1 },
  { "awful", -1 },
  { "great", 1 },
  { "horrible", -1 },
  { "fantastic", 1 },
  { "dreadful", -1 },
  { "superb", 1 },
  { "atrocious", -1 },
  { "excellent", 1 },
  { "pathetic", -1 },
  { "brilliant", 1 },
  { "abysmal", -1 },
  { "magnificent", 1 },
  { "repulsive", -1 },
  { "outstanding", 1 },
  { "heinous", -1 },
  { "remarkable", 1 },
  { "appalling", -1 },
  { "splendid", 1 },
  { "disgusting", -1 },
  { "glorious", 1 },
  { "abhorrent", -1 },
  { "marvelous", 1 },
  { "detestable", -1 },
  { "stupendous", 1 },
  { "vile", -1 }
};

int main() {
  char input[1024];
  int sentiment = 0;
  int i;

  printf("Enter a sentence: ");
  fgets(input, 1024, stdin);

  char *token = strtok(input, " ");
  while (token != NULL) {
    for (i = 0; i < sizeof(words) / sizeof(word_sentiment); i++) {
      if (strcmp(token, words[i].word) == 0) {
        sentiment += words[i].sentiment;
        break;
      }
    }

    token = strtok(NULL, " ");
  }

  if (sentiment > 0) {
    printf("The sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentence is negative.\n");
  } else {
    printf("The sentence is neutral.\n");
  }

  return 0;
}