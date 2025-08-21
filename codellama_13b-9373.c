//Code Llama-13B DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_address;
  struct sockaddr_in client_address;
  int addrlen = sizeof(client_address);

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  // Set the server address
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the server socket
  bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address));

  // Listen for incoming connections
  listen(server_fd, MAX_CONNECTIONS);

  while (1) {
    // Accept an incoming connection
    client_fd = accept(server_fd, (struct sockaddr*)&client_address, (socklen_t*)&addrlen);

    // Read data from the client
    char buffer[1024];
    int n = read(client_fd, buffer, 1024);
    if (n < 0) {
      perror("ERROR reading from socket");
      return 1;
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Send a response to the client
    char response[] = "Hello, client!";
    send(client_fd, response, strlen(response), 0);

    // Close the client socket
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}