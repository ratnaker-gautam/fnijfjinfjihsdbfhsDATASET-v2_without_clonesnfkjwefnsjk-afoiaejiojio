//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_WORD_LENGTH 100

int main() {
  // Get the input text from the user.
  char text[10000];
  printf("Enter the text you want to summarize: ");
  fgets(text, sizeof(text), stdin);

  // Tokenize the text into sentences.
  char sentences[MAX_SENTENCES][MAX_WORDS_PER_SENTENCE][MAX_WORD_LENGTH];
  int num_sentences = 0;
  char *sentence = strtok(text, ".");
  while (sentence != NULL) {
    strcpy(sentences[num_sentences++], sentence);
    sentence = strtok(NULL, ".");
  }

  // Calculate the score of each sentence.
  int scores[MAX_SENTENCES];
  for (int i = 0; i < num_sentences; i++) {
    int score = 0;

    // Give a higher score to sentences that are longer.
    score += strlen(sentences[i]);

    // Give a higher score to sentences that contain more unique words.
    int unique_words[MAX_WORDS_PER_SENTENCE];
    int num_unique_words = 0;
    char *word = strtok(sentences[i], " ");
    while (word != NULL) {
      int found = 0;
      for (int j = 0; j < num_unique_words; j++) {
        if (strcmp(word, unique_words[j]) == 0) {
          found = 1;
          break;
        }
      }
      if (!found) {
        unique_words[num_unique_words++] = word;
      }
      word = strtok(NULL, " ");
    }
    score += num_unique_words;

    // Give a higher score to sentences that contain more stop words.
    char *stop_words[] = {"the", "is", "are", "was", "were", "be", "been", "being", "have", "has", "had", "having", "do", "does", "did", "doing", "say", "says", "said", "saying", "get", "gets", "got", "getting", "make", "makes", "made", "making", "go", "goes", "went", "going", "come", "comes", "came", "coming", "know", "knows", "knew", "knowing", "see", "sees", "saw", "seeing", "think", "thinks", "thought", "thinking", "want", "wants", "wanted", "wanting", "need", "needs", "needed", "needing", "like", "likes", "liked", "liking", "have", "has", "had", "having", "can", "could", "may", "might", "will", "would", "should", "must"};
    int num_stop_words = 0;
    word = strtok(sentences[i], " ");
    while (word != NULL) {
      for (int j = 0; j < sizeof(stop_words) / sizeof(char *); j++) {
        if (strcmp(word, stop_words[j]) == 0) {
          num_stop_words++;
          break;
        }
      }
      word = strtok(NULL, " ");
    }
    score += num_stop_words;

    scores[i] = score;
  }

  // Sort the sentences by their score.
  for (int i = 0; i < num_sentences - 1; i++) {
    for (int j = i + 1; j < num_sentences; j++) {
      if (scores[i] < scores[j]) {
        int temp = scores[i];
        scores[i] = scores[j];
        scores[j] = temp;

        char temp_sentence[MAX_WORDS_PER_SENTENCE][MAX_WORD_LENGTH];
        strcpy(temp_sentence, sentences[i]);
        strcpy(sentences[i], sentences[j]);
        strcpy(sentences[j], temp_sentence);
      }
    }
  }

  // Generate the summary.
  char summary[1000];
  int summary_length = 0;
  for (int i = 0; i < num_sentences; i++) {
    if (summary_length + strlen(sentences[i]) < 1000) {
      strcat(summary, sentences[i]);
      strcat(summary, ". ");
      summary_length += strlen(sentences[i]) + 2;
    } else {
      break;
    }
  }

  // Print the summary.
  printf("Summary: %s", summary);

  return 0;
}