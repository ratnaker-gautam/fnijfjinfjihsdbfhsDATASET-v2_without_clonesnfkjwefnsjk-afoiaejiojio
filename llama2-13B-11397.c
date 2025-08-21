//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket failed with error: ");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed with error: ");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("Listen failed with error: ");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Accept failed with error: ");
      exit(EXIT_FAILURE);
    }

    char client_message[MAX_CLIENT_LENGTH];
    read(client_sock, client_message, MAX_CLIENT_LENGTH);

    printf("Client message: %s\n", client_message);

    char server_message[MAX_SERVER_LENGTH];
    snprintf(server_message, MAX_SERVER_LENGTH, "Greetings, human! How may I serve you today? 🤖");
    write(client_sock, server_message, strlen(server_message));

    close(client_sock);
  }

  close(sock);

  return 0;
}