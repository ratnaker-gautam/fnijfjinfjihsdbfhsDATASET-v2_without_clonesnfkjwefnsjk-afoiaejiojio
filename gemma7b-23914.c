//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: optimized
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 200

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_sentence(char *sentence) {
  char *words_array[MAX_WORDS];
  int num_words = 0;

  // Tokenize the sentence
  char *word = strtok(sentence, " ");
  while (word) {
    words_array[num_words++] = word;
    word = strtok(NULL, " ");
  }

  // Calculate word frequency
  for (int i = 0; i < num_words; i++) {
    Word *word_ptr = NULL;
    for (int j = 0; j < MAX_WORDS; j++) {
      if (words[j].word == words_array[i]) {
        word_ptr = &words[j];
      }
    }

    if (word_ptr == NULL) {
      words[MAX_WORDS - 1].word = strdup(words_array[i]);
      words[MAX_WORDS - 1].frequency = 1;
    } else {
      word_ptr->frequency++;
    }
  }
}

int main() {
  char sentence[] = "This is a sample sentence with many words. The words are repeated several times.";

  analyze_sentence(sentence);

  // Print word frequency
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}