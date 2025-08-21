//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_SPAM_WORDS 100

// Initialize the database of spam words
char *spam_words[MAX_SPAM_WORDS] = {"viagra", "free", "money", "click", "offer", "win", "prize", "urgent", "limited", "exclusive"};

// Initialize the database of common words
char *common_words[MAX_WORDS] = {"the", "is", "are", "was", "were", "be", "been", "being", "have", "has", "had", "having", "do", "does", "did", "doing", "would", "could", "should", "can", "cannot", "may", "might", "must", "will", "shall", "would", "should", "could", "may", "might", "must", "can", "cannot", "will", "shall", "would", "can", "could", "may", "might", "must", "will", "shall", "would", "should", "can", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall", "would", "could", "may", "might", "must", "will", "shall"};

// Check if a word is a spam word
int is_spam_word(char *word) {
  for (int i = 0; i < MAX_SPAM_WORDS; i++) {
    if (strcmp(word, spam_words[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

// Check if a word is a common word
int is_common_word(char *word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(word, common_words[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

// Calculate the spam score of a message
int calculate_spam_score(char *message) {
  int score = 0;

  // Tokenize the message
  char *tokens[MAX_WORDS];
  int num_tokens = 0;
  char *token = strtok(message, " ,.");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ,.");
  }

  // Calculate the spam score
  for (int i = 0; i < num_tokens; i++) {
    if (is_spam_word(tokens[i])) {
      score += 5;
    } else if (!is_common_word(tokens[i])) {
      score += 1;
    }
  }

  return score;
}

// Classify a message as spam or not spam
int classify_message(char *message) {
  int spam_score = calculate_spam_score(message);

  if (spam_score > 10) {
    return 1;
  } else {
    return 0;
  }
}

// Print the spam status of a message
void print_spam_status(char *message) {
  int spam_score = calculate_spam_score(message);

  if (classify_message(message)) {
    printf("Spam message: %s\n", message);
  } else {
    printf("Not spam message: %s\n", message);
  }
}

// Main function
int main() {
  // Get the message from the user
  char message[1024];
  printf("Enter the message: ");
  fgets(message, 1024, stdin);

  // Print the spam status of the message
  print_spam_status(message);

  return 0;
}