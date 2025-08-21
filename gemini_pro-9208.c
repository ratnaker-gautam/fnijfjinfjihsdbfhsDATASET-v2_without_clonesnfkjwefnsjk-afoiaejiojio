//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#define SHM_SIZE 1024
#define SEM_KEY 1234

int main()
{
  int shm_id, sem_id;
  char *shm_ptr;
  struct sembuf sem_op;

  // Create shared memory segment
  shm_id = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0666);
  if (shm_id == -1) {
    perror("shmget");
    exit(1);
  }

  // Attach shared memory segment to current process
  shm_ptr = shmat(shm_id, NULL, 0);
  if (shm_ptr == (char *)-1) {
    perror("shmat");
    exit(1);
  }

  // Create semaphore set
  sem_id = semget(SEM_KEY, 1, IPC_CREAT | 0666);
  if (sem_id == -1) {
    perror("semget");
    exit(1);
  }

  // Initialize semaphore to 1
  sem_op.sem_num = 0;
  sem_op.sem_op = 1;
  sem_op.sem_flg = 0;
  if (semop(sem_id, &sem_op, 1) == -1) {
    perror("semop");
    exit(1);
  }

  // Producer process writes to shared memory
  while (1) {
    // Acquire semaphore
    sem_op.sem_op = -1;
    if (semop(sem_id, &sem_op, 1) == -1) {
      perror("semop");
      exit(1);
    }

    // Write to shared memory
    sprintf(shm_ptr, "Hello from producer!");

    // Release semaphore
    sem_op.sem_op = 1;
    if (semop(sem_id, &sem_op, 1) == -1) {
      perror("semop");
      exit(1);
    }

    // Sleep for a bit
    sleep(1);
  }

  // Consumer process reads from shared memory
  while (1) {
    // Acquire semaphore
    sem_op.sem_op = -1;
    if (semop(sem_id, &sem_op, 1) == -1) {
      perror("semop");
      exit(1);
    }

    // Read from shared memory
    printf("%s\n", shm_ptr);

    // Release semaphore
    sem_op.sem_op = 1;
    if (semop(sem_id, &sem_op, 1) == -1) {
      perror("semop");
      exit(1);
    }

    // Sleep for a bit
    sleep(1);
  }

  // Detach shared memory segment from current process
  if (shmdt(shm_ptr) == -1) {
    perror("shmdt");
    exit(1);
  }

  // Remove shared memory segment
  if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
    perror("shmctl");
    exit(1);
  }

  // Remove semaphore set
  if (semctl(sem_id, 0, IPC_RMID) == -1) {
    perror("semctl");
    exit(1);
  }

  return 0;
}