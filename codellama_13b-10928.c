//Code Llama-13B DATASET v1.0 Category: Networking ; Style: rigorous
// This is a rigorous C Networking example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Set the socket address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the address
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 1) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept");
    exit(1);
  }

  // Read from the client socket
  char buffer[1024];
  int n = read(client_sock, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Write the message to the client socket
  char message[] = "Hello, client!";
  if (write(client_sock, message, strlen(message)) < 0) {
    perror("write");
    exit(1);
  }

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}