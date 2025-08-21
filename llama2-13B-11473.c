//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = inet_addr("127.0.0.1")
  };

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  int bytes_read;

  while (1) {
    printf("> ");
    fgets(buffer, BUFFER_SIZE, stdin);
    buffer[strcspn(buffer, "\n")] = 0;

    if (strcmp(buffer, "QUIT\n") == 0) {
      break;
    }

    if (send(sock, buffer, strlen(buffer), 0) < 0) {
      perror("send failed");
      exit(EXIT_FAILURE);
    }

    bytes_read = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_read < 0) {
      perror("recv failed");
      exit(EXIT_FAILURE);
    }

    printf("%s\n", buffer);
  }

  close(sock);
  return 0;
}