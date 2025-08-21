//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(1234);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr*) &client, &client_len)) < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Handle incoming messages
    while (1) {
      recv(client_fd, buffer, BUFFER_SIZE, 0);
      printf("Client message: %s\n", buffer);

      // Send a response back to the client
      char* message = "You said:";
      send(client_fd, message, strlen(message), 0);

      // Check if the client has sent a quit message
      if (strcmp(buffer, "quit") == 0) {
        break;
      }
    }

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}