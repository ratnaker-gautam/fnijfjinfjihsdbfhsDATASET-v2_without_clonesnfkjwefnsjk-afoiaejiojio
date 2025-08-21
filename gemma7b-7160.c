//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <string.h>

int main() {
  char msg[] = "Hey there, spammer! We're onto you!";
  int score = spam_detector(msg);
  switch (score) {
    case 0:
      printf("Message is clean.\n");
      break;
    case 1:
      printf("Message has some suspicious content.\n");
      break;
    case 2:
      printf("Message is definitely spam.\n");
      break;
  }
  return 0;
}

int spam_detector(char *msg) {
  int words_count = count_words(msg);
  int exclamation_marks_count = count_exclamation_marks(msg);
  int suspicious_words_count = count_suspicious_words(msg);

  return words_count + exclamation_marks_count + suspicious_words_count;
}

int count_words(char *msg) {
  char *word_ptr = strtok(msg, " ");
  int words_count = 0;
  while (word_ptr) {
    words_count++;
    word_ptr = strtok(NULL, " ");
  }
  return words_count;
}

int count_exclamation_marks(char *msg) {
  char *exclamation_mark_ptr = strchr(msg, '!');
  int exclamation_marks_count = 0;
  while (exclamation_mark_ptr) {
    exclamation_marks_count++;
    exclamation_mark_ptr = strchr(NULL, '!');
  }
  return exclamation_marks_count;
}

int count_suspicious_words(char *msg) {
  char *suspicious_words_ptr = strstr(msg, "free");
  int suspicious_words_count = 0;
  while (suspicious_words_ptr) {
    suspicious_words_count++;
    suspicious_words_ptr = strstr(NULL, "free");
  }
  return suspicious_words_count;
}