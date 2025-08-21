//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: real-life
#include <stdio.h>
#include <string.h>

void text_summarizer(char *text) {
  int text_length = strlen(text);
  char *summary = (char *)malloc(text_length * 0.2);

  // Remove stop words and punctuation
  char *stop_words[] = {"the", "a", "of", "to", "in", "at", "for", "in", "that", "with", "by", "from", "about", "an", "a", "the"};
  for (int i = 0; i < text_length; i++) {
    for (int j = 0; j < 12; j++) {
      if (text[i] == stop_words[j][0] && text[i + 1] != ' ' && text[i + 1] != '\0') {
        text[i] = '\0';
      }
    }
  }

  // Reduce sentence length
  int sentence_length = 0;
  char *sentence = NULL;
  for (int i = 0; i < text_length; i++) {
    if (sentence == NULL || text[i] != '.'){
      sentence = (char *)realloc(sentence, (sentence_length + 1) * sizeof(char));
      sentence[sentence_length++] = text[i];
    } else {
      sentence_length = 0;
      sentence = NULL;
    }
  }

  // Create summary
  int summary_length = 0;
  summary = (char *)realloc(summary, (summary_length + 1) * sizeof(char));
  summary[summary_length++] = '\0';
  for (int i = 0; i < sentence_length; i++) {
    summary[summary_length++] = sentence[i];
  }

  // Print summary
  printf("Summary:\n\n");
  printf("%s", summary);
  free(summary);
  free(sentence);
}

int main() {
  char text[] = "The quick brown fox jumps over the lazy dog. The swift parrot flies to the east. The wise old tree stands tall. A group of students are studying English. The computer science class is learning about algorithms and data structures.";

  text_summarizer(text);

  return 0;
}