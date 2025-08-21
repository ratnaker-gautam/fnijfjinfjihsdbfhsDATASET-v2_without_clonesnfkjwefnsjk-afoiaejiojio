//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void handle_client(int sockfd) {
  char buffer[MAX_BUFFER_SIZE];
  int bytes_read = read(sockfd, buffer, MAX_BUFFER_SIZE);
  if (bytes_read > 0) {
    printf("Client: %s\n", buffer);
    write(sockfd, buffer, bytes_read);
  } else {
    printf("Error reading from client.\n");
  }
  close(sockfd);
}

int main() {
  int listenfd, sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len;

  listenfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (listenfd == -1) {
    perror("Error creating socket.");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    client_len = sizeof(client_addr);
    sockfd = accept(listenfd, (struct sockaddr *)&client_addr, &client_len);
    if (sockfd == -1) {
      perror("Error accepting client connection.");
      continue;
    }

    handle_client(sockfd);
  }

  close(listenfd);
  return 0;
}