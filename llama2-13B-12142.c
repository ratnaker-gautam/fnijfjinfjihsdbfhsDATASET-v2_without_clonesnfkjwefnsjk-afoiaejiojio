//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int bytes_sent, bytes_received;
  int active_clients = 0;

  // Create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Increment the number of active clients
    active_clients++;

    // Loop until the client disconnects
    while (1) {
      // Receive data from the client
      bytes_received = recv(client_fd, buffer, BUFFER_SIZE, 0);
      if (bytes_received < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
      }

      // Print the received message
      printf("Received message: %s\n", buffer);

      // Send a response back to the client
      bytes_sent = send(client_fd, "Hello, client!", 13, 0);
      if (bytes_sent < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
      }

      // Check if the client has disconnected
      if (bytes_received == 0) {
        break;
      }
    }

    // Decrement the number of active clients
    active_clients--;

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  printf("Server exiting...\n");

  return 0;
}