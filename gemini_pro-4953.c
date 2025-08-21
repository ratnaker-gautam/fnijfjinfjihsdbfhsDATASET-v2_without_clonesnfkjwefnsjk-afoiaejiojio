//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Ada Lovelace
// Ada Lovelace Port Scanner
// A work of art in the realm of digital exploration,
// where curiosity and precision intertwine.

// Prelude
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Constants
#define MAX_PORTS 65535
#define MAX_THREADS 50

// Thread Structures
typedef struct thread_args {
  int start;
  int end;
  char *ip;
} thread_args;

// Thread Function
void *scan_ports(void *args) {
  thread_args *targs = (thread_args *)args;
  int sockfd;
  struct sockaddr_in serv_addr;
  int port;
  for (port = targs->start; port <= targs->end; port++) {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
      perror("Could not create socket");
      exit(EXIT_FAILURE);
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr(targs->ip);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == 0) {
      printf("Port %d open on %s\n", port, targs->ip);
    }
    close(sockfd);
  }
  free(targs);
  pthread_exit(NULL);
}

// Main Function
int main(int argc, char *argv[]) {
  // Graceful Departure
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <ip> <num_threads>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Variables
  pthread_t threads[MAX_THREADS];
  char *ip = argv[1];
  int num_threads = atoi(argv[2]);
  int ports_per_thread = MAX_PORTS / num_threads;
  int i;

  // Threading Magic
  for (i = 0; i < num_threads; i++) {
    thread_args *targs = malloc(sizeof(thread_args));
    targs->start = i * ports_per_thread;
    targs->end = (i + 1) * ports_per_thread - 1;
    targs->ip = ip;
    if (pthread_create(&threads[i], NULL, scan_ports, (void *)targs) != 0) {
      perror("Could not create thread");
      exit(EXIT_FAILURE);
    }
  }

  // Waiting for Threads
  for (i = 0; i < num_threads; i++) {
    if (pthread_join(threads[i], NULL) != 0) {
      perror("Could not join thread");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}