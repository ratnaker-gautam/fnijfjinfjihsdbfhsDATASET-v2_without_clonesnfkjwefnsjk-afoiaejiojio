//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, 3);

  printf("Listening for incoming connections...\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  char buffer[BUFFER_SIZE];
  while (1) {
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Read failed");
      exit(EXIT_FAILURE);
    }

    buffer[bytes_read] = '\0';
    printf("Received message: %s\n", buffer);

    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);
  }

  close(client_sock);
  close(sock);

  return 0;
}