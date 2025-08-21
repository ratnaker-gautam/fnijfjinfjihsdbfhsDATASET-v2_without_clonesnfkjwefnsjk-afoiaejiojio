//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

// Message queue key, unique for each project
#define MSGKEY 123456

// Create a message queue
int create_msg_queue() {
  int msgqid;

  // Create a message queue with the specified key and permissions
  msgqid = msgget(MSGKEY, IPC_CREAT | 0666);
  if (msgqid < 0) {
    perror("Error creating message queue");
    exit(1);
  }

  return msgqid;
}

// Open an existing message queue
int open_msg_queue() {
  int msgqid;

  // Open the message queue with the specified key
  msgqid = msgget(MSGKEY, 0);
  if (msgqid < 0) {
    perror("Error opening message queue");
    exit(1);
  }

  return msgqid;
}

// Send a message to the message queue
void send_msg(int msgqid, char *msg) {
  struct msgbuf {
    long mtype;   // Message type
    char mtext[100];  // Message text
  };

  struct msgbuf message;

  // Set the message type and text
  message.mtype = 1;
  strcpy(message.mtext, msg);

  // Send the message to the queue
  if (msgsnd(msgqid, &message, sizeof(message), 0) < 0) {
    perror("Error sending message");
    exit(1);
  }

  printf("Message sent: %s\n", msg);
}

// Receive a message from the message queue
char *recv_msg(int msgqid) {
  struct msgbuf {
    long mtype;   // Message type
    char mtext[100];  // Message text
  };

  struct msgbuf message;

  // Receive the message from the queue
  if (msgrcv(msgqid, &message, sizeof(message), 1, 0) < 0) {
    perror("Error receiving message");
    exit(1);
  }

  printf("Message received: %s\n", message.mtext);

  return message.mtext;
}

// Delete a message queue
void delete_msg_queue(int msgqid) {
  // Delete the message queue
  if (msgctl(msgqid, IPC_RMID, NULL) < 0) {
    perror("Error deleting message queue");
    exit(1);
  }
}

int main() {
  int msgqid;

  // Create or open the message queue
  msgqid = create_msg_queue();

  // Send a message to the queue
  send_msg(msgqid, "Hello from the future!");

  // Receive a message from the queue
  char *msg = recv_msg(msgqid);

  // Print the received message
  printf("Received message: %s\n", msg);

  // Delete the message queue
  delete_msg_queue(msgqid);

  return 0;
}