//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Define the communication channel
#define COMM_CHANNEL 13

// Define the message types
#define MSG_ADD 1
#define MSG_SUB 2
#define MSG_MUL 3

// Define the message sizes
#define MSG_SIZE 4

// Define the process IDs
#define PID_Parent 1
#define PID_Child 2

int main() {
  // Create the parent process
  pid_t pid = fork();
  if (pid < 0) {
    perror("fork failed");
    exit(1);
  } else if (pid == 0) {
    // Child process
    char message[MSG_SIZE];
    int sum = 0;

    // Listen for messages from the parent process
    while (1) {
      read(COMM_CHANNEL, message, MSG_SIZE);
      switch (message[0]) {
        case MSG_ADD:
          sum += atoi(message + 1);
          break;
        case MSG_SUB:
          sum -= atoi(message + 1);
          break;
        case MSG_MUL:
          sum *= atoi(message + 1);
          break;
      }
      printf("Child: %d\n", sum);
    }
  } else {
    // Parent process
    char message[MSG_SIZE];
    int num1 = 10, num2 = 20;

    // Send messages to the child process
    sprintf(message, "%d", num1);
    write(COMM_CHANNEL, message, strlen(message));
    sprintf(message, "%d", num2);
    write(COMM_CHANNEL, message, strlen(message));

    // Wait for the child process to finish
    wait(NULL);
  }

  return 0;
}