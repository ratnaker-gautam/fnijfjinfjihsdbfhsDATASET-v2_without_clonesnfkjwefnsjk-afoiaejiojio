//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MESSAGE_LENGTH 200
#define MAX_ENTRY_LENGTH 500

// Global variables
char currentDate[20];
char currentEntry[MAX_ENTRY_LENGTH];
char randomMessage[MAX_MESSAGE_LENGTH];

// Function to generate a random message
void generateRandomMessage() {
  srand(time(NULL));
  int messageLength = rand() % 2 + 1;
  char message[messageLength];
  for (int i = 0; i < messageLength; i++) {
    message[i] = 'a' + rand() % 26;
  }
  strcpy(randomMessage, message);
}

int main() {
  // Initialize current date and entry
  getDate();
  printf("Today is %s\n", currentDate);
  printf("What's on your mind today? ");
  fgets(currentEntry, MAX_ENTRY_LENGTH, stdin);

  // Generate a random message
  generateRandomMessage();

  // Print the random message
  printf("Here's a message of encouragement for you today: %s\n", randomMessage);

  // Ask the user if they want to continue
  printf("Do you want to continue writing in your diary? (y/n): ");
  char answer = getchar();
  if (answer == 'y' || answer == 'Y') {
    // Clear the entry and prompt the user again
    currentEntry[0] = '\0';
    printf("What's next? ");
  } else {
    printf("Goodbye! Come back soon!\n");
    return 0;
  }

  // Repeat the process until the user decides to stop
  return 0;
}

// Function to get the current date
void getDate() {
  time_t now = time(NULL);
  struct tm *timeinfo = localtime(&now);
  strftime(currentDate, sizeof(currentDate), "%m/%d/%Y", timeinfo);
}