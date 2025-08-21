//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // Any available port
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    sock = accept(sock, (struct sockaddr *)NULL, NULL);

    // Receive data from the client
    recv(sock, buffer, 256, 0);

    // Print the received data
    printf("Received message: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);
  }

  return 0;
}