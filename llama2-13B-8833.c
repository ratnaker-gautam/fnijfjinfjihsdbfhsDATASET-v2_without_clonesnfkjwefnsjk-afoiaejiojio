//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 256

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = inet_addr("127.0.0.1")
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  char buffer[MAX_MESSAGE_LEN];
  int bytes_read = read(client_sock, buffer, MAX_MESSAGE_LEN);
  if (bytes_read < 0) {
    perror("read failed");
    exit(1);
  }

  printf("Received message: %s\n", buffer);

  char *message = "Hello, client!";
  int bytes_written = write(client_sock, message, strlen(message));
  if (bytes_written < 0) {
    perror("write failed");
    exit(1);
  }

  close(client_sock);

  printf("Connection closed\n");

  return 0;
}