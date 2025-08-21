//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>

// Maximum number of ports to scan
#define MAX_PORTS 1024

// Maximum number of threads to use
#define MAX_THREADS 100

// Mutex to protect the shared data
pthread_mutex_t mutex;

// Condition variable to wait for all threads to finish
pthread_cond_t cond;

// Array to store the scan results
int scan_results[MAX_PORTS];

// Function to scan a single port
void *scan_port(void *arg) {
  // Get the port number
  int port = *(int *)arg;

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  struct timeval timeout;
  timeout.tv_sec = 1;
  timeout.tv_usec = 0;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Connect to the port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    scan_results[port] = -1;
  } else {
    scan_results[port] = 0;
  }

  // Close the socket
  close(sockfd);

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main(int argc, char **argv) {
  // Check the number of arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <target IP>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create an array of thread IDs
  pthread_t threads[MAX_THREADS];

  // Create a thread for each port
  for (int port = 0; port < MAX_PORTS; port++) {
    pthread_create(&threads[port], NULL, scan_port, &port);
  }

  // Wait for all threads to finish
  pthread_mutex_lock(&mutex);
  while (pthread_cond_wait(&cond, &mutex) != 0);
  pthread_mutex_unlock(&mutex);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  // Print the scan results
  for (int port = 0; port < MAX_PORTS; port++) {
    if (scan_results[port] == 0) {
      printf("Port %d is open\n", port);
    } else {
      printf("Port %d is closed\n", port);
    }
  }

  return EXIT_SUCCESS;
}