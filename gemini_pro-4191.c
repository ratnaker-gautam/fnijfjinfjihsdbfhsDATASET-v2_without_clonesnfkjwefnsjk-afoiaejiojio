//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>

#define SEM_KEY 1234

// Create a semaphore set
int create_sem(int nsems)
{
  int semid;

  semid = semget(SEM_KEY, nsems, IPC_CREAT | IPC_EXCL | 0666);
  if (semid == -1)
  {
    perror("semget");
    exit(1);
  }

  return semid;
}

// Initialize a semaphore
int init_sem(int semid, int semnum, int value)
{
  union semun
  {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
  } arg;

  arg.val = value;
  if (semctl(semid, semnum, SETVAL, arg) == -1)
  {
    perror("semctl");
    exit(1);
  }

  return 0;
}

// Perform a semaphore operation
int sem_op(int semid, int semnum, int op)
{
  struct sembuf op_buf;

  op_buf.sem_num = semnum;
  op_buf.sem_op = op;
  op_buf.sem_flg = 0;
  if (semop(semid, &op_buf, 1) == -1)
  {
    perror("semop");
    exit(1);
  }

  return 0;
}

int main()
{
  int semid, pid;

  // Create a semaphore set with two semaphores
  semid = create_sem(2);

  // Initialize the first semaphore to 1
  init_sem(semid, 0, 1);

  // Initialize the second semaphore to 0
  init_sem(semid, 1, 0);

  // Fork a child process
  pid = fork();
  if (pid == -1)
  {
    perror("fork");
    exit(1);
  }

  // Child process
  if (pid == 0)
  {
    // Wait for the first semaphore to become available
    sem_op(semid, 0, -1);

    printf("Child process is running\n");

    // Increment the second semaphore
    sem_op(semid, 1, 1);

    exit(0);
  }

  // Parent process
  else
  {
    // Wait for the second semaphore to become available
    sem_op(semid, 1, -1);

    printf("Parent process is running\n");

    // Increment the first semaphore
    sem_op(semid, 0, 1);

    wait(NULL);
  }

  // Remove the semaphore set
  semctl(semid, 0, IPC_RMID);

  return 0;
}