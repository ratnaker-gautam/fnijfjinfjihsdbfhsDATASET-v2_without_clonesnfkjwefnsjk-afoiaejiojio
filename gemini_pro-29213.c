//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

// Define the encryption key
#define ENCRYPTION_KEY "my_secret_key"

// Define the maximum size of the input buffer
#define MAX_BUFFER_SIZE 1024

// Define the number of threads to use
#define NUM_THREADS 4

// Define the mutex to protect the input buffer
pthread_mutex_t input_buffer_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable to signal when the input buffer is full
pthread_cond_t input_buffer_full = PTHREAD_COND_INITIALIZER;

// Define the condition variable to signal when the input buffer is empty
pthread_cond_t input_buffer_empty = PTHREAD_COND_INITIALIZER;

// Define the input buffer
char input_buffer[MAX_BUFFER_SIZE];

// Define the output buffer
char output_buffer[MAX_BUFFER_SIZE];

// Define the thread function
void *encrypt_thread(void *args) {
  // Get the thread number
  int thread_num = *((int *)args);

  // Loop until the input buffer is empty
  while (1) {
    // Lock the mutex to protect the input buffer
    pthread_mutex_lock(&input_buffer_mutex);

    // Wait until the input buffer is full
    while (strlen(input_buffer) == 0) {
      pthread_cond_wait(&input_buffer_full, &input_buffer_mutex);
    }

    // Get the next line from the input buffer
    char *input_line = strtok(input_buffer, "\n");

    // Unlock the mutex to release the input buffer
    pthread_mutex_unlock(&input_buffer_mutex);

    // Check if the input line is empty
    if (input_line == NULL) {
      break;
    }

    // Encrypt the input line
    int input_length = strlen(input_line);
    for (int i = 0; i < input_length; i++) {
      input_line[i] = input_line[i] ^ ENCRYPTION_KEY[i % strlen(ENCRYPTION_KEY)];
    }

    // Append the encrypted line to the output buffer
    pthread_mutex_lock(&input_buffer_mutex);
    strcat(output_buffer, input_line);
    strcat(output_buffer, "\n");
    pthread_mutex_unlock(&input_buffer_mutex);

    // Signal that the output buffer is full
    pthread_cond_signal(&input_buffer_empty);
  }

  return NULL;
}

int main() {
  // Create the thread pool
  pthread_t threads[NUM_THREADS];

  // Create the arguments for the threads
  int thread_nums[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_nums[i] = i;
  }

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, encrypt_thread, (void *)&thread_nums[i]);
  }

  // Get the input from the user
  printf("Enter the text to encrypt:\n");
  while (1) {
    // Lock the mutex to protect the input buffer
    pthread_mutex_lock(&input_buffer_mutex);

    // Get the next line from the user
    char *input_line = fgets(input_buffer, MAX_BUFFER_SIZE, stdin);

    // Unlock the mutex to release the input buffer
    pthread_mutex_unlock(&input_buffer_mutex);

    // Check if the input line is empty
    if (input_line == NULL) {
      break;
    }

    // Signal that the input buffer is full
    pthread_cond_signal(&input_buffer_full);
  }

  // Wait for the threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the encrypted text
  printf("Encrypted text:\n%s\n", output_buffer);

  return 0;
}