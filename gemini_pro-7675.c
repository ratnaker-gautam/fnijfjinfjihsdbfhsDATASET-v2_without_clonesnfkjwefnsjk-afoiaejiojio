//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>

#define SEM_KEY 1234
#define SHM_KEY 5678
#define SHM_SIZE 1024

int main() {
  // Create a semaphore.
  int sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0600);
  if (sem_id == -1) {
    perror("semget");
    exit(1);
  }

  // Initialize the semaphore.
  semctl(sem_id, 0, SETVAL, 0);

  // Create a shared memory segment.
  int shm_id = shmget(SHM_KEY, SHM_SIZE, IPC_CREAT | 0600);
  if (shm_id == -1) {
    perror("shmget");
    exit(1);
  }

  // Attach the shared memory segment to the current process.
  void *shm_ptr = shmat(shm_id, NULL, 0);
  if (shm_ptr == (void *)-1) {
    perror("shmat");
    exit(1);
  }

  // Create a child process.
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(1);
  }

  if (child_pid == 0) {
    // Child process.
    
    // Acquire the semaphore.
    semop(sem_id, &(struct sembuf){0, -1, 0}, 1);

    // Write to the shared memory segment.
    sprintf(shm_ptr, "Hello from the child process!");
    
    printf("child write data to shared memory: %s\n", shm_ptr);

    // Release the semaphore.
    semop(sem_id, &(struct sembuf){0, 1, 0}, 1);
    
    exit(0);
  } else {
    // Parent process.
    
    // Acquire the semaphore.
    semop(sem_id, &(struct sembuf){0, -1, 0}, 1);

    // Read from the shared memory segment.
    char* data = shm_ptr;
    printf("parent read data from shared memory: %s\n", data);

    // Release the semaphore.
    semop(sem_id, &(struct sembuf){0, 1, 0}, 1);
  }

  // Detach the shared memory segment from the current process.
  shmdt(shm_ptr);

  // Delete the shared memory segment.
  shmctl(shm_id, IPC_RMID, NULL);

  // Delete the semaphore.
  semctl(sem_id, 0, IPC_RMID);

  return 0;
}