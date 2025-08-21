//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  char buffer[1024];
  while (1) {
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("Read failed");
      exit(1);
    }

    printf("Client message: %s\n", buffer);

    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    if (bytes_read == 0) {
      break;
    }
  }

  close(client_sock);
  close(sock);

  printf("Server shutting down...\n");
  return 0;
}