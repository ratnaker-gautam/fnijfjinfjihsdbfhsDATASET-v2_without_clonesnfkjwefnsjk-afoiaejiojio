//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <time.h>

#define HOST "localhost"
#define PORT 8080

int main() {
  int sockfd, connfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];
  time_t start_time, end_time;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Binding to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Waiting for connection
  connfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (connfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Start timer
  start_time = time(NULL);

  // Sending and receiving data
  while (1) {
    int bytes_read = read(connfd, buffer, 1024);
    if (bytes_read > 0) {
      write(connfd, buffer, bytes_read);
    } else if (bytes_read == 0) {
      break;
    } else {
      perror("Error reading/writing");
      exit(1);
    }
  }

  // Stop timer
  end_time = time(NULL);

  // Calculate uptime
  int uptime = (end_time - start_time) * 100 / 60;

  // Print uptime
  printf("Uptime: %d%%", uptime);

  // Close connections
  close(sockfd);
  close(connfd);

  return 0;
}