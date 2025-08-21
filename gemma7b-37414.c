//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected from %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

    // Read client message
    read(newsockfd, buffer, 1024);
    printf("Client message: %s\n", buffer);

    // Send server response
    write(newsockfd, "Hello, client!", 16);

    close(newsockfd);
  }

  return 0;
}