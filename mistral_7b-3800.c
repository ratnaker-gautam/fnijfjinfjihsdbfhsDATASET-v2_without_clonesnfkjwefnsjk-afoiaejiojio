//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to determine sentiment of a single word
bool isHappyWord(char *word) {
  int len = strlen(word);
  if (len < 3) return false;

  for (int i = 0; i < len; i++) {
    if (isalpha(word[i]) && (strchr("aeiou", word[i]) != NULL)) {
      for (int j = i + 1; j < len; j++) {
        if (isalpha(word[j]) && strchr("bcdfghjklmnpqrstvwxyz", word[j]) != NULL) {
          if (i < len - 2 && strcmp(&word[i], "is") == 0 && strchr("aeiou", word[i+2]) != NULL) continue;
          return true;
        }
      }
    }
  }
  return false;
}

// Function to analyze sentiment of a single sentence
bool analyzeSentence(char *sentence) {
  char *words[100];
  int numWords = 0;
  char *token;
  int happinessSum = 0;

  token = strtok(sentence, " .,?!");
  while (token != NULL) {
    if (numWords >= 100) {
      printf("Error: too many words in sentence.\n");
      return false;
    }
    words[numWords] = token;
    numWords++;
    if (isHappyWord(token)) happinessSum += strlen(token);

    token = strtok(NULL, " .,?!");
  }

  double avgWordLength = (double)(happinessSum + (numWords * 4)) / (numWords + 1);
  if (avgWordLength > 10.5) return true;
  if (numWords == 0) return false;
  return happinessSum > (numWords * 5);
}

// Function to analyze sentiment of an entire text
bool analyzeText(char *text) {
  char *sentences[50];
  int numSentences = 0;
  char *token;
  int totalHappiness = 0;

  token = strtok(text, ".\n");
  while (token != NULL) {
    if (numSentences >= 50) {
      printf("Error: too many sentences in text.\n");
      return false;
    }
    sentences[numSentences] = token;
    numSentences++;
    if (analyzeSentence(token)) totalHappiness += strlen(token) * 2;

    token = strtok(NULL, ".\n");
  }

  double avgSentenceLength = (double)(totalHappiness + (numSentences * 10)) / (numSentences + 1);
  if (avgSentenceLength > 20.5) return true;
  if (numSentences == 0) return false;
  return totalHappiness > (numSentences * 20);
}

int main() {
  char text[1000];
  printf("Enter some text to analyze the mood:\n");
  fgets(text, sizeof(text), stdin);
  text[strcspn(text, "\n")] = '\0';

  if (analyzeText(text)) printf("This text is happy!\n");
  else printf("This text is sad.\n");

  return 0;
}