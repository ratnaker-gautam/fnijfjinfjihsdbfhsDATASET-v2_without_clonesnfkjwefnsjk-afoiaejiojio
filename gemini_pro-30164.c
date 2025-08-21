//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_LENGTH_PER_WORD 100

struct sentence {
  char words[MAX_WORDS_PER_SENTENCE][MAX_LENGTH_PER_WORD];
  int num_words;
};

struct text {
  struct sentence sentences[MAX_SENTENCES];
  int num_sentences;
};

struct text_summary {
  char sentences[MAX_SENTENCES][MAX_LENGTH_PER_WORD];
  int num_sentences;
};

void read_text(struct text *text) {
  char line[1000];
  int num_sentences = 0;
  while (fgets(line, sizeof(line), stdin) != NULL) {
    struct sentence sentence;
    sentence.num_words = 0;
    char *word = strtok(line, " ");
    while (word != NULL) {
      strcpy(sentence.words[sentence.num_words], word);
      sentence.num_words++;
      word = strtok(NULL, " ");
    }
    text->sentences[num_sentences] = sentence;
    num_sentences++;
  }
  text->num_sentences = num_sentences;
}

void summarize_text(struct text *text, struct text_summary *summary) {
  summary->num_sentences = 0;
  for (int i = 0; i < text->num_sentences; i++) {
    struct sentence sentence = text->sentences[i];
    if (sentence.num_words > 0) {
      strcpy(summary->sentences[summary->num_sentences], sentence.words[0]);
      summary->num_sentences++;
    }
  }
}

void print_summary(struct text_summary *summary) {
  for (int i = 0; i < summary->num_sentences; i++) {
    printf("%s ", summary->sentences[i]);
  }
  printf("\n");
}

int main() {
  struct text text;
  struct text_summary summary;
  read_text(&text);
  summarize_text(&text, &summary);
  print_summary(&summary);
  return 0;
}