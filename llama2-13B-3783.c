//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  char buffer[MAX_MESSAGE_LEN];
  int client_len = sizeof(struct sockaddr_in);
  int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);

  while (1) {
    bzero(buffer, MAX_MESSAGE_LEN);
    int bytes_read = read(client_sock, buffer, MAX_MESSAGE_LEN);
    if (bytes_read < 0) {
      perror("read failed");
      exit(1);
    }

    printf("Received message: %s\n", buffer);

    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}