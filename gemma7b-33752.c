//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  char buffer[1024];

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind socket to port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Send welcome message
    write(newsockfd, "Welcome to the uptime monitor!", 33);

    // Receive client message
    read(newsockfd, buffer, 1024);

    // Check if message is uptime or downtime
    if (strcmp(buffer, "UP") == 0) {
      printf("Client: %s is UP\n", client_addr.sin_addr.s_addr);
    } else if (strcmp(buffer, "DOWN") == 0) {
      printf("Client: %s is DOWN\n", client_addr.sin_addr.s_addr);
    }

    // Close client connection
    close(newsockfd);
  }

  return 0;
}