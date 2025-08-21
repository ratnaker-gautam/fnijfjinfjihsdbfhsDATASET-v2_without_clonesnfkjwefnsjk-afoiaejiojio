//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENTS 5

int main(void) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Set up the address structure
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }

  printf("Listening for connections...\n");

  // Loop indefinitely to handle incoming connections
  while (1) {
    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("Error accepting connection");
      exit(EXIT_FAILURE);
    }

    // Print the client's IP address and port
    printf("Connected from: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Handle the client connection
    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("Error reading from client");
      exit(EXIT_FAILURE);
    }

    // Print the client's message
    printf("Client message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    int bytes_written = write(client_sock, message, strlen(message));
    if (bytes_written < 0) {
      perror("Error writing to client");
      exit(EXIT_FAILURE);
    }

    // Close the client connection
    close(client_sock);
  }

  return 0;
}