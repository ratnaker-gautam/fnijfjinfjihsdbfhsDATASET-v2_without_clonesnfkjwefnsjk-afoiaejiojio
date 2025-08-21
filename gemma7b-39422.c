//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_CONN 10

void handle_client(int sockfd) {
  char buffer[1024];
  int nread, nwrite;

  nread = read(sockfd, buffer, 1024);
  if (nread == -1) {
    perror("Error reading from socket");
    close(sockfd);
    return;
  }

  printf("Client: %s\n", buffer);

  nwrite = write(sockfd, buffer, nread);
  if (nwrite == -1) {
    perror("Error writing to socket");
    close(sockfd);
    return;
  }

  close(sockfd);
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  int backlog = 10;

  // Bind socket to port 8080
  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Listen for connections
  listen(sockfd, backlog);

  // Handle clients
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd == -1) {
      perror("Error accepting connection");
      continue;
    }

    handle_client(newsockfd);
  }

  return 0;
}