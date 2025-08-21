//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  printf("Server listening on port 8080...\n");

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    memset(buffer, 0, 1024);
    read(newsockfd, buffer, 1024);
    printf("Client message: %s\n", buffer);

    memset(buffer, 0, 1024);
    sprintf(buffer, "Hello, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer) + 1);

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}