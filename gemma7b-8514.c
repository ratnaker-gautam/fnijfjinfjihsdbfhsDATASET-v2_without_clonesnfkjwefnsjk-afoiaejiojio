//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_MSG_LEN 2048

void AnalyzeMessage(char *message) {
  // 1. Check for common spam indicators
  char *indicators[] = {"free", "lottery", "miracle", "prize", "guaranteed"};
  for (int i = 0; i < 5; i++) {
    if (strstr(message, indicators[i]) != NULL) {
      return;
    }
  }

  // 2. Analyze sender's domain
  char *domain = strchr(message, "@");
  if (domain != NULL) {
    char *blacklist[] = {"hotmail.com", "yahoo.com", "aol.com"};
    for (int i = 0; i < 3; i++) {
      if (strcmp(domain, blacklist[i]) == 0) {
        return;
      }
    }
  }

  // 3. Check for suspicious formatting
  if (strlen(message) < 50) {
    return;
  }
  if (message[0] == ' ' || message[0] == '\t') {
    return;
  }
  if (strstr(message, "!!!")) {
    return;
  }

  // 4. Analyze content for emotional manipulation
  char *emotions[] = {"happy", "sad", "angry", "fearful"};
  for (int i = 0; i < 4; i++) {
    if (strstr(message, emotions[i]) != NULL) {
      return;
    }
  }

  // 5. If all checks pass, mark the message as legitimate
  printf("Message is legitimate.\n");
}

int main() {
  char message[MAX_MSG_LEN];

  // Get the message from the user
  printf("Enter the message: ");
  fgets(message, MAX_MSG_LEN, stdin);

  // Analyze the message
  AnalyzeMessage(message);

  return 0;
}