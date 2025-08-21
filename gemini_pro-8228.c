//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 1234

struct mymsgbuf {
  long mtype;
  char mtext[200];
};

int main() {
  int msqid;
  struct mymsgbuf msg;
  int len;

  // Create a message queue
  if ((msqid = msgget(MSGKEY, IPC_CREAT | 0666)) < 0) {
    perror("msgget");
    exit(1);
  }

  // Send a message to the queue
  msg.mtype = 1;
  strcpy(msg.mtext, "Hello, world!");
  len = strlen(msg.mtext);
  if (msgsnd(msqid, &msg, len + 1, 0) < 0) {
    perror("msgsnd");
    exit(1);
  }

  // Receive a message from the queue
  if (msgrcv(msqid, &msg, 200, 1, 0) < 0) {
    perror("msgrcv");
    exit(1);
  }

  // Print the message
  printf("Received message: %s\n", msg.mtext);

  // Remove the message queue
  if (msgctl(msqid, IPC_RMID, NULL) < 0) {
    perror("msgctl");
    exit(1);
  }

  return 0;
}