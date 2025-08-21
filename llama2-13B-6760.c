//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: artistic
// The Artistic Socket Programmer's Delight

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock; // Our socket, a canvas for artistic expression
  struct sockaddr_in server_addr; // The server's address, a masterpiece of code
  char message[256]; // Our message, a brush stroke of data
  int recv_len; // The length of the received message, a mystery to unravel

  // Create the socket, a blank slate
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address, a symphony of code
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket, a delicate dance of connections
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections, a moment of anticipation
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection, a brush stroke of fate
  sock = accept(sock, NULL, NULL);
  if (sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Send a message, a stroke of the pen
  strcpy(message, "Hello, client!");
  send(sock, message, strlen(message), 0);

  // Receive a message, a dance of the bytes
  recv_len = recv(sock, NULL, 0, 0);
  if (recv_len < 0) {
    perror("Receiving failed");
    exit(EXIT_FAILURE);
  }

  // Print the received message, a work of art
  printf("Received message: %s\n", message);

  // Close the socket, a final flourish
  close(sock);

  return 0;
}