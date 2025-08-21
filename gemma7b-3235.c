//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>

#define PORT 8080

void handle_client(int sockfd) {
  char buffer[1024] = { 0 };
  int read_bytes = recv(sockfd, buffer, 1024, 0);
  if (read_bytes > 0) {
    printf("Client: %s\n", buffer);
    send(sockfd, buffer, read_bytes, 0);
  } else {
    perror("Error reading from client");
  }
  close(sockfd);
}

int main() {
  int sockfd;
  struct sockaddr_in sock_addr;
  sock_addr.sin_family = AF_INET;
  sock_addr.sin_port = htons(PORT);
  sock_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr));

  while (1) {
    struct sockaddr_in client_addr;
    int client_sockfd;
    socklen_t client_len = sizeof(client_addr);

    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd > 0) {
      handle_client(client_sockfd);
    } else {
      perror("Error accepting client connection");
    }
  }

  close(sockfd);
  return 0;
}