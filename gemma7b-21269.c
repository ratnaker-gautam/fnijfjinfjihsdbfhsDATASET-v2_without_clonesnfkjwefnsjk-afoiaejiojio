//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSG_QUEUE_NAME "my_message_queue"
#define MSG_MAX_LENGTH 1024

typedef struct Message {
  char sender[256];
  char recipient[256];
  char subject[256];
  char message[MSG_MAX_LENGTH];
} Message;

int main() {
  int msg_id;
  Message msg;

  // Create a message queue
  if ((msg_id = msgget(IPC_PRIVATE, IPC_CREAT)) < 0) {
    perror("Error creating message queue");
    exit(1);
  }

  // Prepare the message
  strcpy(msg.sender, "Alice");
  strcpy(msg.recipient, "Bob");
  strcpy(msg.subject, "Secret message");
  strcpy(msg.message, "Meet me at the clock tower!");

  // Send the message
  if (msgsnd(msg_id, &msg, sizeof(Message), 0) < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Receive the message
  if (msgrcv(msg_id, &msg, sizeof(Message), 0, NULL) < 0) {
    perror("Error receiving message");
    exit(1);
  }

  // Print the message
  printf("From: %s\n", msg.sender);
  printf("To: %s\n", msg.recipient);
  printf("Subject: %s\n", msg.subject);
  printf("Message: %s\n", msg.message);

  return 0;
}