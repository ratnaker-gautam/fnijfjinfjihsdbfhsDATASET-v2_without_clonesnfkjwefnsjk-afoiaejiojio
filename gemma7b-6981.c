//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_WORDS 10
#define MAX_SENTENCE_LENGTH 256

typedef struct CAT_WORD {
  char word[MAX_WORDS];
  int frequency;
} CAT_WORD;

typedef struct CAT_SENTENCE {
  char sentence[MAX_SENTENCE_LENGTH];
  CAT_WORD words[MAX_WORDS];
  int word_count;
} CAT_SENTENCE;

int main() {
  CAT_SENTENCE sentences[5] = {
    {"The quick brown fox jumps over the lazy dog.", 5},
    {"A cat sat on the mat.", 3},
    {"The sun shines bright.", 2},
    {"The sky is blue.", 2},
    {"A banana is a fruit.", 2}
  };

  int i = 0;
  for (i = 0; i < 5; i++) {
    printf("Sentence %d: %s\n", i + 1, sentences[i].sentence);
  }

  printf("\nWord Statistics:\n");

  int j = 0;
  for (j = 0; j < MAX_WORDS; j++) {
    int word_frequency = 0;
    for (i = 0; i < 5; i++) {
      CAT_WORD word = sentences[i].words[j];
      if (word.word[0] != '\0') {
        word_frequency++;
      }
    }

    if (word_frequency > 0) {
      printf("Word %s: %d\n", sentences[0].words[j].word, word_frequency);
    }
  }

  return 0;
}