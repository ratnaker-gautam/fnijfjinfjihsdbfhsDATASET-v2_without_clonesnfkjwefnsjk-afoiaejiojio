//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
// Prepare for a journey into the realm of sentiment analysis, a quest to decode emotions hidden within text.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An array of positive and negative words to guide our analysis.
char *positive_words[] = {"great", "amazing", "awesome", "wonderful", "superb"};
char *negative_words[] = {"bad", "terrible", "awful", "horrible", "dreadful"};

int main() {
  // Grasp the text we seek to analyze.
  char text[1000];
  printf("Enter the text to unravel: ");
  fgets(text, 1000, stdin);

  // Initialize our sentiment analysis counters.
  int positive_count = 0;
  int negative_count = 0;

  // Embark on our linguistic adventure, dissecting the text word by word.
  char *word;
  word = strtok(text, " ");
  while (word != NULL) {
    // Check if the word is in our dictionary of positive emotions.
    for (int i = 0; i < sizeof(positive_words) / sizeof(char *); i++) {
      if (strcmp(word, positive_words[i]) == 0) {
        positive_count++;
        break;
      }
    }

    // Now, let's explore the realm of negative emotions.
    for (int i = 0; i < sizeof(negative_words) / sizeof(char *); i++) {
      if (strcmp(word, negative_words[i]) == 0) {
        negative_count++;
        break;
      }
    }

    // Continue our journey through the text, one word at a time.
    word = strtok(NULL, " ");
  }

  // Time to unravel the emotional tapestry we have discovered.
  if (positive_count > negative_count) {
    printf("The text conveys a positive sentiment.\n");
  } else if (negative_count > positive_count) {
    printf("The text conveys a negative sentiment.\n");
  } else {
    printf("Neutral ground, the text has no clear sentiment.\n");
  }

  // Our analysis concludes, leaving us with a deeper understanding of the emotions embedded in the text.

  return 0;
}