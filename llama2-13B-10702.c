//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 512

int main() {
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_MESSAGE_LEN];
  int message_len;

  // Create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Read the client message
    message_len = read(client_fd, buffer, MAX_MESSAGE_LEN);
    if (message_len < 0) {
      perror("Read failed");
      exit(EXIT_FAILURE);
    }

    // Print the client message
    printf("Received message from client: %s\n", buffer);

    // Send a happy response back to the client
    char *message = "Hello, happy client!";
    send(client_fd, message, strlen(message), 0);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}