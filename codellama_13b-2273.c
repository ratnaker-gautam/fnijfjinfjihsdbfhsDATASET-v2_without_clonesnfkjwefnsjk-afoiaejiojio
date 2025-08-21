//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAX_CLIENTS 5

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  char buffer[256];
  socklen_t client_len = sizeof(client_addr);

  // Create the socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("Error accepting connection");
      exit(1);
    }

    // Read data from the client
    if (read(client_sock, buffer, 256) < 0) {
      perror("Error reading from client");
      exit(1);
    }

    // Print the received data
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    if (write(client_sock, "Hello, client!", 14) < 0) {
      perror("Error writing to client");
      exit(1);
    }

    // Close the connection
    close(client_sock);
  }

  // Close the socket
  close(sock);

  return 0;
}