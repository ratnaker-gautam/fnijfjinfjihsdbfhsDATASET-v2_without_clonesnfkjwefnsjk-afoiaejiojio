//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock;
  struct sockaddr_in server;
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  int client_sock;
  socklen_t client_len = sizeof(struct sockaddr_in);
  client_sock = accept(sock, (struct sockaddr *)&server, &client_len);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  printf("Connection accepted from %s\n", inet_ntoa(server.sin_addr));

  char buffer[1024];
  int bytes_read;
  bytes_read = read(client_sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("Read failed");
    exit(1);
  }

  printf("Received message: %s\n", buffer);

  char *message = "Hello, client!";
  send(client_sock, message, strlen(message), 0);

  close(client_sock);
  close(sock);

  return 0;
}