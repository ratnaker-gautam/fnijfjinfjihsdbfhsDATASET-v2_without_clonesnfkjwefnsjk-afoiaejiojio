//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

// Recursive function to create a shared memory segment and store a message in it.
int create_shared_memory(int depth, int key) {
  // Create the shared memory segment.
  int shmid = shmget(key, 1024, IPC_CREAT | 0666);
  if (shmid == -1) {
    perror("shmget");
    return -1;
  }

  // Attach the shared memory segment to the current process.
  void *shmaddr = shmat(shmid, NULL, 0);
  if (shmaddr == (void *)-1) {
    perror("shmat");
    return -1;
  }

  // Store the message in the shared memory segment.
  char *message = "Hello from depth ";
  sprintf(shmaddr, "%s%d", message, depth);

  // Detach the shared memory segment from the current process.
  if (shmdt(shmaddr) == -1) {
    perror("shmdt");
    return -1;
  }

  // If the depth is greater than 0, create a child process and call the function recursively.
  if (depth > 0) {
    pid_t pid = fork();
    if (pid == -1) {
      perror("fork");
      return -1;
    } else if (pid == 0) {
      // Child process.
      int new_depth = depth - 1;
      int new_key = key + 1;
      int status = create_shared_memory(new_depth, new_key);
      exit(status);
    } else {
      // Parent process.
      int status;
      waitpid(pid, &status, 0);
      if (WEXITSTATUS(status) != 0) {
        return -1;
      }
    }
  }

  return 0;
}

// Recursive function to read the message from the shared memory segment and print it.
int read_shared_memory(int depth, int key) {
  // Attach the shared memory segment to the current process.
  int shmid = shmget(key, 1024, 0);
  if (shmid == -1) {
    perror("shmget");
    return -1;
  }

  // Attach the shared memory segment to the current process.
  void *shmaddr = shmat(shmid, NULL, 0);
  if (shmaddr == (void *)-1) {
    perror("shmat");
    return -1;
  }

  // Read the message from the shared memory segment.
  char *message = (char *)shmaddr;
  printf("%s\n", message);

  // Detach the shared memory segment from the current process.
  if (shmdt(shmaddr) == -1) {
    perror("shmdt");
    return -1;
  }

  // If the depth is greater than 0, create a child process and call the function recursively.
  if (depth > 0) {
    pid_t pid = fork();
    if (pid == -1) {
      perror("fork");
      return -1;
    } else if (pid == 0) {
      // Child process.
      int new_depth = depth - 1;
      int new_key = key + 1;
      int status = read_shared_memory(new_depth, new_key);
      exit(status);
    } else {
      // Parent process.
      int status;
      waitpid(pid, &status, 0);
      if (WEXITSTATUS(status) != 0) {
        return -1;
      }
    }
  }

  return 0;
}

int main() {
  // Create the shared memory segment and store a message in it.
  int depth = 10;
  int key = 1234;
  int status = create_shared_memory(depth, key);
  if (status != 0) {
    return status;
  }

  // Read the message from the shared memory segment and print it.
  status = read_shared_memory(depth, key);
  if (status != 0) {
    return status;
  }

  return 0;
}