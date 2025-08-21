//GEMINI-pro DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
  char username[50];
  char password[50];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

pthread_mutex_t lock;

// Thread function to add a password
void *add_password(void *arg) {
  Password *password = (Password *)arg;

  pthread_mutex_lock(&lock);
  passwords[num_passwords] = *password;
  num_passwords++;
  pthread_mutex_unlock(&lock);

  return NULL;
}

// Thread function to get a password
void *get_password(void *arg) {
  char *username = (char *)arg;
  Password *password;

  pthread_mutex_lock(&lock);
  for (int i = 0; i < num_passwords; i++) {
    if (strcmp(passwords[i].username, username) == 0) {
      password = &passwords[i];
      break;
    }
  }
  pthread_mutex_unlock(&lock);

  return password;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&lock, NULL);

  // Create a thread to add a password
  Password password1;
  strcpy(password1.username, "user1");
  strcpy(password1.password, "password1");
  pthread_t add_password_thread;
  pthread_create(&add_password_thread, NULL, add_password, &password1);

  // Create a thread to get a password
  char username[] = "user1";
  pthread_t get_password_thread;
  pthread_create(&get_password_thread, NULL, get_password, username);

  // Join the threads
  pthread_join(add_password_thread, NULL);
  pthread_join(get_password_thread, NULL);

  // Output the password
  Password *password = (Password *)pthread_getspecific(get_password_thread);
  printf("Username: %s, Password: %s\n", password->username, password->password);

  // Destroy the mutex
  pthread_mutex_destroy(&lock);

  return 0;
}