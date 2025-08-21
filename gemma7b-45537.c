//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {

  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  char buffer[MAX_BUFFER_SIZE];
  time_t start_time, end_time, uptime;
  int bytes_read;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Binding the socket
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listening for clients
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Start timer
    start_time = time(NULL);

    // Reading client message
    bytes_read = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Error reading client message");
      continue;
    }

    // Calculate uptime
    end_time = time(NULL);
    uptime = end_time - start_time;

    // Send uptime
    snprintf(buffer, MAX_BUFFER_SIZE, "Uptime: %d seconds", uptime);
    write(newsockfd, buffer, strlen(buffer));

    // Close client connection
    close(newsockfd);
  }

  return 0;
}