//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of spam filters
#define MAX_FILTERS 10

// Define the maximum length of a spam filter
#define MAX_FILTER_LENGTH 100

// Define the maximum number of spam messages
#define MAX_MESSAGES 1000

// Define the maximum length of a spam message
#define MAX_MESSAGE_LENGTH 10000

// Define the spam detection threshold
#define SPAM_THRESHOLD 0.5

// Define the spam filter data structure
typedef struct {
  char filter[MAX_FILTER_LENGTH];
  int weight;
} SpamFilter;

// Define the spam message data structure
typedef struct {
  char message[MAX_MESSAGE_LENGTH];
  int score;
} SpamMessage;

// Initialize the spam filters
SpamFilter filters[MAX_FILTERS] = {
  {"buy now", 1},
  {"free gift", 1},
  {"click here", 1},
  {"earn money", 1},
  {"lose weight", 1},
  {"make money", 1},
  {"save money", 1},
  {"win a prize", 1},
  {"you have won", 1},
  {"your account has been compromised", 1}
};

// Initialize the spam messages
SpamMessage messages[MAX_MESSAGES];

// Load the spam messages from a file
int load_messages(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  int i = 0;
  while (fgets(messages[i].message, MAX_MESSAGE_LENGTH, fp) != NULL) {
    messages[i].score = 0;
    i++;
  }

  fclose(fp);

  return i;
}

// Detect spam messages
void detect_spam(int num_messages) {
  for (int i = 0; i < num_messages; i++) {
    for (int j = 0; j < MAX_FILTERS; j++) {
      if (strstr(messages[i].message, filters[j].filter) != NULL) {
        messages[i].score += filters[j].weight;
      }
    }

    if (messages[i].score >= SPAM_THRESHOLD) {
      printf("Message %d is spam: %s\n", i + 1, messages[i].message);
    }
  }
}

// Main function
int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  int num_messages = load_messages(argv[1]);
  if (num_messages == -1) {
    printf("Error loading messages from file\n");
    return -1;
  }

  detect_spam(num_messages);

  return 0;
}