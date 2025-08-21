//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

void handle_client(int sockfd) {
  char buffer[1024];
  int nread = read(sockfd, buffer, 1024);
  if (nread > 0) {
    printf("Client: %s\n", buffer);
    write(sockfd, buffer, nread);
  } else {
    perror("Error reading from client");
  }
  close(sockfd);
}

int main() {
  int sockfd;
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

  for (;;) {
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (sockfd < 0) {
      perror("Error accepting client");
    } else {
      handle_client(sockfd);
    }
  }

  close(sockfd);

  return 0;
}