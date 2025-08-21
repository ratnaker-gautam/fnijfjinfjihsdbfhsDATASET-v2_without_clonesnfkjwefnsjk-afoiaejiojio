//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: irregular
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
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  struct sockaddr_in server, client;
  char buffer[MAX_CLIENT_LENGTH];

  // Server side
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(1234);

  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  printf("Listening for connections...\n");

  while (1) {
    int client_sock = accept(sock, (struct sockaddr *)&client, NULL);
    if (client_sock < 0) {
      perror("Error accepting connection");
      exit(1);
    }

    // Client side
    printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));

    // Send a random message from the server to the client
    char *message = "Hello, this is a random message from the server!";
    send(client_sock, message, strlen(message), 0);

    // Receive a message from the client and print it
    recv(client_sock, buffer, MAX_CLIENT_LENGTH, 0);
    printf("Received message from client: %s\n", buffer);

    // Close the client socket
    close(client_sock);
  }

  close(sock);

  return 0;
}