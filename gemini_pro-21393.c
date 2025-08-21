//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 4
#define MAX_MESSAGES 100
#define MAX_MESSAGE_SIZE 100

typedef struct {
  int id;
  char name[MAX_MESSAGE_SIZE];
  char message[MAX_MESSAGE_SIZE];
  time_t timestamp;
} Message;

Message messages[MAX_MESSAGES];
int num_messages = 0;
sem_t message_lock;

void *player_thread(void *arg) {
  int id = *(int *)arg;
  char name[MAX_MESSAGE_SIZE];
  char message[MAX_MESSAGE_SIZE];

  // Generate a random name
  sprintf(name, "Player%d", id);

  while (1) {
    // Generate a random message
    sprintf(message, "Message from %s: %d", name, rand() % 100);

    // Acquire the lock
    sem_wait(&message_lock);

    // Add the message to the array
    messages[num_messages].id = id;
    strcpy(messages[num_messages].name, name);
    strcpy(messages[num_messages].message, message);
    messages[num_messages].timestamp = time(NULL);
    num_messages++;

    // Release the lock
    sem_post(&message_lock);

    // Sleep for a random amount of time
    usleep(rand() % 1000000);
  }

  return NULL;
}

int main() {
  int i;
  pthread_t players[MAX_PLAYERS];
  int player_ids[MAX_PLAYERS];

  // Initialize the semaphore
  sem_init(&message_lock, 0, 1);

  // Create the player threads
  for (i = 0; i < MAX_PLAYERS; i++) {
    player_ids[i] = i;
    pthread_create(&players[i], NULL, player_thread, &player_ids[i]);
  }

  // Join the player threads
  for (i = 0; i < MAX_PLAYERS; i++) {
    pthread_join(players[i], NULL);
  }

  // Destroy the semaphore
  sem_destroy(&message_lock);

  // Print the messages
  for (i = 0; i < num_messages; i++) {
    printf("%s: %s (%ld)\n", messages[i].name, messages[i].message, messages[i].timestamp);
  }

  return 0;
}