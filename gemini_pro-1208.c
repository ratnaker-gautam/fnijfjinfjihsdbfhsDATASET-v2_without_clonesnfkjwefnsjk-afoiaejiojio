//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
  // Define the shared memory segment.
  const key_t key = 1234;
  const int size = 4096;
  int shmid = shmget(key, size, IPC_CREAT | 0666);
  if (shmid == -1) {
    perror("shmget");
    return -1;
  }

  // Attach the shared memory segment to the current process.
  void* shm = shmat(shmid, NULL, 0);
  if (shm == (void*)-1) {
    perror("shmat");
    return -1;
  }

  // Fork a child process.
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    return -1;
  }

  // The child process writes to the shared memory segment.
  if (pid == 0) {
    snprintf(shm, size, "Hello from the child process!");
    shmdt(shm);
    exit(0);
  }

  // The parent process waits for the child process to finish.
  int status;
  wait(&status);

  // The parent process reads from the shared memory segment.
  printf("%s\n", shm);

  // Detach the shared memory segment from the current process.
  shmdt(shm);

  // Delete the shared memory segment.
  shmctl(shmid, IPC_RMID, NULL);

  return 0;
}