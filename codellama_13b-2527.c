//Code Llama-13B DATASET v1.0 Category: Networking ; Style: minimalist
// Unique C Networking Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the address and port
  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_port = htons(PORT);
  address.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Error listening for incoming connections");
    exit(1);
  }

  printf("Listening for incoming connections on port %d...\n", PORT);

  // Accept incoming connections
  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("Error accepting incoming connection");
      exit(1);
    }

    printf("Connection accepted from client\n");

    // Read data from the client
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Error reading from client");
      exit(1);
    }

    // Echo the data back to the client
    int bytes_written = write(client_sock, buffer, bytes_read);
    if (bytes_written < 0) {
      perror("Error writing to client");
      exit(1);
    }

    printf("Echoed %d bytes to client\n", bytes_written);

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}