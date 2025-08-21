//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, new_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int num_clients = 0;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(1234);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  while (1) {
    // Accept an incoming connection
    new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (new_sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Add the new client to the list of connected clients
    num_clients++;

    // Loop through the list of connected clients and print their messages
    for (int i = 0; i < num_clients; i++) {
      if (recv(new_sock, buffer, BUFFER_SIZE, 0) > 0) {
        printf("Client %d: %s\n", i, buffer);
      }
    }

    // Send a message to all connected clients
    for (int i = 0; i < num_clients; i++) {
      if (send(new_sock, "Hello, client!", 13, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
      }
    }

    // Close the new socket
    close(new_sock);
  }

  return 0;
}