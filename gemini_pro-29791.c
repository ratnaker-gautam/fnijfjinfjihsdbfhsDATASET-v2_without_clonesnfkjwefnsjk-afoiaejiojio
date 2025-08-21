//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam words, words are optional and can be customized
char *spam_words[] = {"FREE", "MONEY", "PRIZE", "WIN", "EARN", "CASH", "OFFER"};

// Spam phrases, phrases are optional and can be customized
char *spam_phrases[] = {"Click here to claim", "No catch, no gimmicks", "This is not a scam", "Limited time offer"};

// Check if a string contains any spam words or phrases
int is_spam(char *str) {
  // Convert the string to lowercase for case-insensitive comparison
  char *lower_str = strdup(str);
  for (int i = 0; i < strlen(lower_str); i++) {
    lower_str[i] = tolower(lower_str[i]);
  }

  // Check if the string contains any spam words
  for (int i = 0; i < sizeof(spam_words) / sizeof(char *); i++) {
    if (strstr(lower_str, spam_words[i]) != NULL) {
      free(lower_str);
      return 1;
    }
  }

  // Check if the string contains any spam phrases
  for (int i = 0; i < sizeof(spam_phrases) / sizeof(char *); i++) {
    if (strstr(lower_str, spam_phrases[i]) != NULL) {
      free(lower_str);
      return 1;
    }
  }

  free(lower_str);
  return 0;
}

int main() {
  // Sample email body
  char *email_body =
      "Hi there,\n\nI'm writing to ask you about something. I recently saw an ad for a free cruise and I was wondering if you knew anything about it. It seems too good to be true, but I'd love to learn more.\n\nThanks,\nJohn";

  // Check if the email body contains any spam words or phrases
  int spam = is_spam(email_body);

  if (spam) {
    printf("Whoa, this email looks like spam!\n");
  } else {
    printf("Hmm, this email doesn't seem to be spam.\n");
  }

  return 0;
}