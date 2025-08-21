//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MSGKEY 12345

struct msgbuf {
  long mtype;
  char mtext[200];
};

int main() {
  int msqid;
  struct msgbuf msg;
  pid_t pid;
  int status;

  // Create the message queue
  msqid = msgget(MSGKEY, IPC_CREAT | 0666);
  if (msqid < 0) {
    perror("msgget");
    exit(EXIT_FAILURE);
  }

  // Create the child process
  pid = fork();
  if (pid < 0) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // Child process (Juliet)
  if (pid == 0) {
    // Send a message to Romeo
    msg.mtype = 1;
    strcpy(msg.mtext, "My dearest Romeo, I love thee!");
    msgsnd(msqid, &msg, sizeof(msg.mtext), 0);

    // Wait for Romeo's reply
    msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0);
    printf("Juliet: %s\n", msg.mtext);

    exit(EXIT_SUCCESS);
  }

  // Parent process (Romeo)
  else {
    // Wait for Juliet's message
    msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0);
    printf("Romeo: %s\n", msg.mtext);

    // Send a reply to Juliet
    msg.mtype = 2;
    strcpy(msg.mtext, "My dearest Juliet, I love thee too!");
    msgsnd(msqid, &msg, sizeof(msg.mtext), 0);

    // Wait for Juliet to exit
    wait(&status);

    // Delete the message queue
    msgctl(msqid, IPC_RMID, NULL);

    exit(EXIT_SUCCESS);
  }

  return 0;
}