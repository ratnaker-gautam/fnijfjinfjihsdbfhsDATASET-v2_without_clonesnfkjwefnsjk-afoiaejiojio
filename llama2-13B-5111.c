//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[MAX_CLIENT_LENGTH];

  // Curious creation of server socket
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);
  if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(1);
  }

  // Curious listening for clients
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(1);
  }

  printf("Listening for clients...\n");

  // Curious acceptance of clients
  int client_sock = accept(sock, (struct sockaddr*) &client, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  // Curious reading from clients
  printf("Client connected! Reading...\n");
  read(client_sock, buffer, MAX_CLIENT_LENGTH);
  printf("Received message: %s\n", buffer);

  // Curious writing to clients
  char *message = "Hello, curious client!";
  send(client_sock, message, strlen(message), 0);

  // Curious closing of clients
  close(client_sock);

  // Curious shutdown of server
  shutdown(sock, SHUT_RDWR);

  // Curious closing of server
  close(sock);

  return 0;
}