//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char const *argv[]) {
  int client_fd, ret;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];

  if (argc != 2) {
    printf("Usage: %s <server_ip>\n", argv[0]);
    return -1;
  }

  if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return -1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  if (connect(client_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return -1;
  }

  printf("Connected to %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

  while (1) {
    printf("Enter message to send: ");
    fgets(buffer, BUFFER_SIZE, stdin);

    if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
      perror("send");
      break;
    }

    memset(buffer, 0, BUFFER_SIZE);

    if (recv(client_fd, buffer, BUFFER_SIZE, 0) < 0) {
      perror("recv");
      break;
    }

    printf("Server response: %s\n", buffer);
  }

  close(client_fd);

  return 0;
}