//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <time.h>
#include <pthread.h>

// Define the maximum number of hosts to scan
#define MAX_HOSTS 255

// Define the timeout for each host scan
#define TIMEOUT 1000

// Define the port to scan
#define PORT 80

// Define the thread pool size
#define THREAD_POOL_SIZE 10

// Define the structure to store the host information
typedef struct {
  char *hostname;
  int status;
} host_info;

// Define the mutex to protect the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable to signal when the thread pool is empty
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Define the thread pool
pthread_t thread_pool[THREAD_POOL_SIZE];

// Define the queue to store the host information
host_info queue[MAX_HOSTS];

// Define the head and tail of the queue
int head = 0;
int tail = 0;

// Define the function to add a host to the queue
void add_host(char *hostname) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Add the host to the queue
  queue[tail].hostname = strdup(hostname);
  queue[tail].status = 0;
  tail++;

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);
}

// Define the function to get a host from the queue
host_info *get_host() {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Wait for the queue to be non-empty
  while (head == tail) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Get the host from the queue
  host_info *host = &queue[head];
  head++;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Return the host
  return host;
}

// Define the function to scan a host
void *scan_host(void *arg) {
  // Get the host information
  host_info *host = (host_info *)arg;

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the timeout
  struct timeval timeout;
  timeout.tv_sec = TIMEOUT / 1000;
  timeout.tv_usec = (TIMEOUT % 1000) * 1000;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Get the host address
  struct hostent *hostent = gethostbyname(host->hostname);
  if (hostent == NULL) {
    perror("gethostbyname");
    exit(EXIT_FAILURE);
  }

  // Connect to the host
  struct sockaddr_in sockaddr;
  sockaddr.sin_family = AF_INET;
  sockaddr.sin_port = htons(PORT);
  sockaddr.sin_addr = *(struct in_addr *)hostent->h_addr;
  if (connect(sockfd, (struct sockaddr *)&sockaddr, sizeof(sockaddr)) == -1) {
    host->status = -1;
  } else {
    host->status = 0;
  }

  // Close the socket
  close(sockfd);

  // Return NULL
  return NULL;
}

// Define the main function
int main(int argc, char **argv) {
  // Check the command line arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <network address>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Get the network address
  char *network_address = argv[1];

  // Generate the hostnames
  char hostnames[MAX_HOSTS][256];
  for (int i = 0; i < MAX_HOSTS; i++) {
    sprintf(hostnames[i], "%s.%d", network_address, i);
  }

  // Add the hosts to the queue
  for (int i = 0; i < MAX_HOSTS; i++) {
    add_host(hostnames[i]);
  }

  // Create the thread pool
  for (int i = 0; i < THREAD_POOL_SIZE; i++) {
    if (pthread_create(&thread_pool[i], NULL, scan_host, NULL) != 0) {
      perror("pthread_create");
      exit(EXIT_FAILURE);
    }
  }

  // Wait for the thread pool to finish
  for (int i = 0; i < THREAD_POOL_SIZE; i++) {
    if (pthread_join(thread_pool[i], NULL) != 0) {
      perror("pthread_join");
      exit(EXIT_FAILURE);
    }
  }

  // Print the results
  for (int i = 0; i < MAX_HOSTS; i++) {
    printf("%s: %s\n", queue[i].hostname, queue[i].status == 0 ? "up" : "down");
  }

  // Exit the program
  exit(EXIT_SUCCESS);
}