//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>

#define DEFAULT_SERVER "www.google.com"
#define DEFAULT_PORT 80
#define DEFAULT_SIZE 1024
#define DEFAULT_ITERATIONS 10

int main(int argc, char **argv) {
  // Parse command line arguments
  char *server = DEFAULT_SERVER;
  int port = DEFAULT_PORT;
  int size = DEFAULT_SIZE;
  int iterations = DEFAULT_ITERATIONS;
  int opt;
  while ((opt = getopt(argc, argv, "s:p:z:i:")) != -1) {
    switch (opt) {
    case 's':
      server = optarg;
      break;
    case 'p':
      port = atoi(optarg);
      break;
    case 'z':
      size = atoi(optarg);
      break;
    case 'i':
      iterations = atoi(optarg);
      break;
    default:
      fprintf(stderr, "Usage: %s [-s server] [-p port] [-z size] [-i iterations]\n", argv[0]);
      exit(EXIT_FAILURE);
    }
  }

  // Resolve server hostname
  struct hostent *host = gethostbyname(server);
  if (host == NULL) {
    fprintf(stderr, "Error: could not resolve hostname %s\n", server);
    exit(EXIT_FAILURE);
  }

  // Create socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("Error: could not create socket");
    exit(EXIT_FAILURE);
  }

  // Connect to server
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr = *(struct in_addr *)host->h_addr;
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("Error: could not connect to server");
    exit(EXIT_FAILURE);
  }

  // Create buffer
  char *buffer = malloc(size);
  if (buffer == NULL) {
    fprintf(stderr, "Error: could not allocate buffer\n");
    exit(EXIT_FAILURE);
  }

  // Send request
  const char *request = "GET / HTTP/1.1\r\nHost: www.google.com\r\nConnection: close\r\n\r\n";
  if (send(sock, request, strlen(request), 0) == -1) {
    perror("Error: could not send request");
    exit(EXIT_FAILURE);
  }

  // Receive response
  int total_bytes = 0;
  struct timeval start, end;
  gettimeofday(&start, NULL);
  while (1) {
    int bytes = recv(sock, buffer, size, 0);
    if (bytes == -1) {
      perror("Error: could not receive response");
      exit(EXIT_FAILURE);
    } else if (bytes == 0) {
      break;
    }
    total_bytes += bytes;
  }
  gettimeofday(&end, NULL);

  // Calculate speed
  double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
  double speed = total_bytes / elapsed;

  // Print results
  printf("Speed: %.2f KB/s\n", speed);

  // Cleanup
  free(buffer);
  close(sock);
  exit(EXIT_SUCCESS);
}