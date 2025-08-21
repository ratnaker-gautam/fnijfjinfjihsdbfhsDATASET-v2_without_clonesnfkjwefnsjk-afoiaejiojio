//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100

// Word sentiment scores
char *positiveWords[] = {"good", "great", "excellent", "awesome"};
char *negativeWords[] = {"bad", "terrible", "awful", "worst"};
int positiveScores[] = {1, 2, 3, 4};
int negativeScores[] = {-1, -2, -3, -4};

// Sentence sentiment analysis
int analyzeSentiment(char *sentence) {
  int score = 0;
  char *words[MAX_WORDS];
  int numWords = 0;

  // Tokenize sentence
  char *word = strtok(sentence, " ");
  while (word != NULL) {
    words[numWords++] = word;
    word = strtok(NULL, " ");
  }

  // Compute sentiment score
  for (int i = 0; i < numWords; i++) {
    for (int j = 0; j < 4; j++) {
      if (strcmp(words[i], positiveWords[j]) == 0) {
        score += positiveScores[j];
      } else if (strcmp(words[i], negativeWords[j]) == 0) {
        score += negativeScores[j];
      }
    }
  }

  return score;
}

// Main function
int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <sentences.txt>\n", argv[0]);
    return 1;
  }

  // Read sentences from file
  FILE *fp;
  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  char sentences[MAX_SENTENCES][100];
  int numSentences = 0;
  char line[100];
  while (fgets(line, 100, fp) != NULL) {
    strcpy(sentences[numSentences++], line);
  }
  fclose(fp);

  // Analyze sentiment for each sentence
  for (int i = 0; i < numSentences; i++) {
    int score = analyzeSentiment(sentences[i]);
    printf("Sentence %d: %s\n", i + 1, sentences[i]);
    printf("Sentiment score: %d\n", score);
    if (score > 0) {
      printf("Sentiment: Positive\n");
    } else if (score < 0) {
      printf("Sentiment: Negative\n");
    } else {
      printf("Sentiment: Neutral\n");
    }
  }

  return 0;
}