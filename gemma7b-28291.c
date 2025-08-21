//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  puts("Server listening...");

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    // Read client message
    int nread = read(newsockfd, buffer, 1024);
    if (nread < 0) {
      perror("Error reading message");
      continue;
    }

    // Print client message
    printf("Client message: %s\n", buffer);

    // Send server message
    char server_message[] = "Hello, client!";
    int nwrite = write(newsockfd, server_message, strlen(server_message));
    if (nwrite < 0) {
      perror("Error sending message");
      continue;
    }

    // Close client connection
    close(newsockfd);
  }

  return 0;
}