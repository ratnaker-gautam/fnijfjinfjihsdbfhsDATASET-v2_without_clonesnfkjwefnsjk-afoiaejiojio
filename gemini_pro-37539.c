//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Define the message structure
typedef struct {
  long mtype;
  char mtext[100];
} message;

// Main function
int main() {
  // Create a message queue
  key_t key = ftok("ipc_key", 1);
  int msgid = msgget(key, IPC_CREAT | 0666);
  if (msgid == -1) {
    perror("msgget");
    exit(1);
  }

  // Send a message to the queue
  message msg;
  msg.mtype = 1;
  strcpy(msg.mtext, "Hello world!");
  if (msgsnd(msgid, &msg, sizeof(msg) - sizeof(long), 0) == -1) {
    perror("msgsnd");
    exit(1);
  }

  // Receive a message from the queue
  if (msgrcv(msgid, &msg, sizeof(msg) - sizeof(long), 0, 0) == -1) {
    perror("msgrcv");
    exit(1);
  }

  // Print the message
  printf("Received message: %s\n", msg.mtext);

  // Destroy the message queue
  if (msgctl(msgid, IPC_RMID, NULL) == -1) {
    perror("msgctl");
    exit(1);
  }

  return 0;
}