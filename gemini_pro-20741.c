//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define PASSWD_LEN 10

struct password {
  char passwd[PASSWD_LEN + 1]; // +1 for '\0'
  int strength;
};

struct result {
  struct password *passwd;
  int strength;
};

pthread_mutex_t mutex;
sem_t sem;

void *worker_thread(void *arg) {
  struct password *passwd = (struct password *)arg;

  // Check password strength
  int strength = 0;
  if (strlen(passwd->passwd) < 8) {
    strength += 1;
  }
  if (strchr(passwd->passwd, '!') || strchr(passwd->passwd, '@') ||
      strchr(passwd->passwd, '#') || strchr(passwd->passwd, '$') ||
      strchr(passwd->passwd, '%') || strchr(passwd->passwd, '^') ||
      strchr(passwd->passwd, '&') || strchr(passwd->passwd, '*')) {
    strength += 1;
  }
  if (strchr(passwd->passwd, '0') || strchr(passwd->passwd, '1') ||
      strchr(passwd->passwd, '2') || strchr(passwd->passwd, '3') ||
      strchr(passwd->passwd, '4') || strchr(passwd->passwd, '5') ||
      strchr(passwd->passwd, '6') || strchr(passwd->passwd, '7') ||
      strchr(passwd->passwd, '8') || strchr(passwd->passwd, '9')) {
    strength += 1;
  }

  passwd->strength = strength;

  // Signal main thread that result is ready
  sem_post(&sem);

  return NULL;
}

int main() {
  pthread_t tid;
  struct password passwd;
  struct result result;

  // Initialize semaphore
  sem_init(&sem, 0, 0);

  // Get password from user
  printf("Enter password: ");
  scanf("%s", passwd.passwd);

  // Create worker thread
  pthread_create(&tid, NULL, worker_thread, &passwd);

  // Wait for result from worker thread
  sem_wait(&sem);

  // Get result from worker thread
  result.passwd = &passwd;
  result.strength = passwd.strength;

  // Print password strength
  printf("Password strength: %d\n", result.strength);

  // Destroy semaphore
  sem_destroy(&sem);

  return 0;
}