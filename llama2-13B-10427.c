//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: grateful
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdio.h>

#define MAX_CLIENT_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock_fd, client_sock_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];
  int num_clients = 0;

  // Create the server socket
  sock_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (sock_fd < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number for the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // Bind the server socket to the address and port
  if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock_fd, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming client connection
    client_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock_fd < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Increment the number of connected clients
    num_clients++;

    // Greet the client and print the number of connected clients
    printf("Client %d connected. Total clients: %d\n", client_sock_fd, num_clients);

    // Read data from the client
    read(client_sock_fd, buffer, BUFFER_SIZE);

    // Print the received data
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, grateful client!";
    send(client_sock_fd, message, strlen(message), 0);

    // Close the client socket
    close(client_sock_fd);
  }

  return 0;
}