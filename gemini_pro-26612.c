//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
  // Create a shared memory segment
  int shmid = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0600);
  if (shmid == -1) {
    perror("shmget");
    return 1;
  }

  // Attach the shared memory segment to the address space of the current process
  char *shm = shmat(shmid, NULL, 0);
  if (shm == (void *)-1) {
    perror("shmat");
    return 1;
  }

  // Write a message to the shared memory segment
  sprintf(shm, "Hello world!");

  // Detach the shared memory segment from the address space of the current process
  shmdt(shm);

  // Create a child process
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    return 1;
  }

  // In the child process, read the message from the shared memory segment
  if (pid == 0) {
    char *shm = shmat(shmid, NULL, 0);
    if (shm == (void *)-1) {
      perror("shmat");
      return 1;
    }

    // Print the message to the standard output
    printf("%s\n", shm);

    // Detach the shared memory segment from the address space of the current process
    shmdt(shm);
  }

  // In the parent process, wait for the child process to finish
  else {
    wait(NULL);

    // Remove the shared memory segment
    shmctl(shmid, IPC_RMID, NULL);
  }

  return 0;
}