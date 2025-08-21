//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <unistd.h>

// This time, we'll use a macro to define the message structure.
typedef struct {
  long mtype;
  char mtext[255];
} message_t;

// And here's our main function.
int main() {
  // First, we need to create a message queue. We'll use the IPC_CREAT flag to
  // create the queue if it doesn't already exist.
  int msgqid = msgget(IPC_PRIVATE, 0666 | IPC_CREAT);
  if (msgqid == -1) {
    perror("msgget");
    exit(EXIT_FAILURE);
  }

  // Now we'll create two child processes.
  pid_t pid1 = fork();
  if (pid1 == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // The first child process will send a message to the parent process.
  if (pid1 == 0) {
    // We'll use the msgsnd function to send the message.
    message_t msg;
    msg.mtype = 1;
    strcpy(msg.mtext, "Hello from the child process!");
    if (msgsnd(msgqid, &msg, sizeof(message_t), 0) == -1) {
      perror("msgsnd");
      exit(EXIT_FAILURE);
    }

    // And then we'll exit.
    exit(EXIT_SUCCESS);
  }

  // The second child process will receive the message from the parent process.
  pid_t pid2 = fork();
  if (pid2 == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // The second child process will receive the message from the parent process.
  if (pid2 == 0) {
    // We'll use the msgrcv function to receive the message.
    message_t msg;
    if (msgrcv(msgqid, &msg, sizeof(message_t), 1, 0) == -1) {
      perror("msgrcv");
      exit(EXIT_FAILURE);
    }

    // And then we'll print the message.
    printf("Received message: %s\n", msg.mtext);

    // And then we'll exit.
    exit(EXIT_SUCCESS);
  }

  // The parent process will wait for both child processes to exit.
  int status;
  waitpid(pid1, &status, 0);
  waitpid(pid2, &status, 0);

  // And then we'll delete the message queue.
  if (msgctl(msgqid, IPC_RMID, NULL) == -1) {
    perror("msgctl");
    exit(EXIT_FAILURE);
  }

  // And that's it!
  return EXIT_SUCCESS;
}