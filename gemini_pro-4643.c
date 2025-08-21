//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#define SHM_SIZE 1024  /* size of shared memory segment */
#define SEM_KEY 123456  /* key for semaphore set */
#define NUM_SEMS 2  /* number of semaphores in set */

int main() {
  int shmid, semid;
  char *shm;
  struct sembuf sem_ops[2];

  /* create shared memory segment */
  shmid = shmget(IPC_PRIVATE, SHM_SIZE, IPC_CREAT | 0600);
  if (shmid == -1) {
    perror("shmget");
    exit(1);
  }

  /* attach shared memory segment to process */
  shm = shmat(shmid, NULL, 0);
  if (shm == (char *)-1) {
    perror("shmat");
    exit(1);
  }

  /* create semaphore set */
  semid = semget(SEM_KEY, NUM_SEMS, IPC_CREAT | 0600);
  if (semid == -1) {
    perror("semget");
    exit(1);
  }

  /* initialize semaphore values */
  semctl(semid, 0, SETVAL, 1);  /* semaphore 0: used by cat to signal when it has finished translating */
  semctl(semid, 1, SETVAL, 0);  /* semaphore 1: used by human to signal when it has input a new line of text to be translated */

  /* loop until human quits */
  while (1) {
    /* wait for human to input a new line of text to be translated */
    sem_ops[0].sem_num = 1;
    sem_ops[0].sem_op = -1;
    sem_ops[0].sem_flg = 0;
    sem_ops[1].sem_num = 0;
    sem_ops[1].sem_op = 0;
    sem_ops[1].sem_flg = 0;
    semop(semid, sem_ops, 2);

    /* translate text from human language to cat language */
    printf("Human: %s", shm);
    translate_to_cat(shm);
    printf("Cat: %s\n", shm);

    /* signal to cat that translation is finished */
    sem_ops[0].sem_num = 0;
    sem_ops[0].sem_op = 1;
    sem_ops[0].sem_flg = 0;
    semop(semid, sem_ops, 1);
  }

  /* detach shared memory segment from process */
  shmdt(shm);

  /* destroy shared memory segment */
  shmctl(shmid, IPC_RMID, NULL);

  /* destroy semaphore set */
  semctl(semid, 0, IPC_RMID, 0);

  return 0;
}

void translate_to_cat(char *text) {
  int i;
  for (i = 0; i < strlen(text); i++) {
    if (text[i] >= 'a' && text[i] <= 'z') {
      text[i] = text[i] - 'a' + 'A';
    } else if (text[i] >= 'A' && text[i] <= 'Z') {
      text[i] = text[i] - 'A' + 'a';
    }
  }
}