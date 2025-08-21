//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define MAX_MSG_SIZE 1024

struct message {
  long mtype;
  char mtext[MAX_MSG_SIZE];
};

int main() {
  // Create a message queue
  int msqid = msgget(IPC_PRIVATE, 0600 | IPC_CREAT);
  if (msqid < 0) {
    perror("msgget");
    exit(EXIT_FAILURE);
  }

  // Create a child process
  pid_t child_pid = fork();
  if (child_pid < 0) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // Child process
  if (child_pid == 0) {
    // Send a message to the parent process
    struct message msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello from the child process");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) < 0) {
      perror("msgsnd");
      exit(EXIT_FAILURE);
    }

    // Receive a message from the parent process
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) < 0) {
      perror("msgrcv");
      exit(EXIT_FAILURE);
    }

    // Print the message from the parent process
    printf("Child received: %s\n", msg.mtext);

    // Exit the child process
    exit(EXIT_SUCCESS);
  }

  // Parent process
  else {
    // Receive a message from the child process
    struct message msg;
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) < 0) {
      perror("msgrcv");
      exit(EXIT_FAILURE);
    }

    // Print the message from the child process
    printf("Parent received: %s\n", msg.mtext);

    // Send a message to the child process
    msg.mtype = 2;
    strcpy(msg.mtext, "Hello from the parent process");
    if (msgsnd(msqid, &msg, sizeof(msg.mtext), 0) < 0) {
      perror("msgsnd");
      exit(EXIT_FAILURE);
    }

    // Wait for the child process to exit
    int status;
    waitpid(child_pid, &status, 0);
    if (status != EXIT_SUCCESS) {
      fprintf(stderr, "Child process exited with status %d\n", status);
      exit(EXIT_FAILURE);
    }

    // Remove the message queue
    if (msgctl(msqid, IPC_RMID, NULL) < 0) {
      perror("msgctl");
      exit(EXIT_FAILURE);
    }

    // Exit the parent process
    exit(EXIT_SUCCESS);
  }

  return 0;
}