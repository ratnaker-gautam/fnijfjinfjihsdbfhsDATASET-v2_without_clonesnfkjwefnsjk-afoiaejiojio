//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <string.h>

int main() {
  char message[1000] = "Spam, ham, spam, eggs, spam, and more spam!";
  int spam_detector = spam_message_analyzer(message);

  if (spam_detector) {
    printf("The message contains spam.\n");
  } else {
    printf("The message does not contain spam.\n");
  }

  return 0;
}

int spam_message_analyzer(char *message) {
  int words_count = count_words(message);
  int spam_word_count = count_spam_words(message);

  if (spam_word_count / words_count * 100 > 50) {
    return 1;
  } else {
    return 0;
  }
}

int count_words(char *message) {
  char *word_ptr = strtok(message, " ");
  int word_count = 0;

  while (word_ptr) {
    word_count++;
    word_ptr = strtok(NULL, " ");
  }

  return word_count;
}

int count_spam_words(char *message) {
  char *spam_word_ptr = strstr(message, "spam");
  int spam_word_count = 0;

  while (spam_word_ptr) {
    spam_word_count++;
    spam_word_ptr = strstr(NULL, "spam");
  }

  return spam_word_count;
}