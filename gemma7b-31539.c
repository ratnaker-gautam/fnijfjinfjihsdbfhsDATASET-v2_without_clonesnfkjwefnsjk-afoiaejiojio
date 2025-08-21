//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

void analyze_sentence(char *sentence) {
  char *words_ptr = sentence;
  char word[MAX_WORDS][MAX_SENTENCE_LENGTH];
  int word_index = 0;

  // Tokenize the sentence into words
  while (words_ptr) {
    char *word_start = words_ptr;
    words_ptr += strcspn(words_ptr, " \t\n") + 1;

    // Store the word and its frequency
    strcpy(word[word_index], word_start);
    words[word_index].frequency = 1;
    word_index++;
  }

  // Calculate word frequency
  for (int i = 0; i < word_index; i++) {
    for (int j = i + 1; j < word_index && strcmp(word[i], word[j]) == 0; j++) {
      words[i].frequency++;
    }
  }
}

int main() {
  char sentence[] = "This is a spam message with too many words and exclamation marks!!!";

  analyze_sentence(sentence);

  // Print the words and their frequency
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}