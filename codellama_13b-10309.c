//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: rigorous
/*
 * client_server_example.c
 *
 * A simple client-server example program in C.
 *
 * Usage:
 * 1. Run the server: `./server`
 * 2. Run the client: `./client`
 *
 * The server will listen on port 5000 and respond to incoming messages.
 * The client will send a message to the server and print the response.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 5000
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
  int sock, client_sock, bytes_read, bytes_sent;
  char buffer[MAX_BUFFER];
  struct sockaddr_in server_addr, client_addr;
  socklen_t addr_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept incoming connections
  addr_len = sizeof(client_addr);
  client_sock = accept(sock, (struct sockaddr *) &client_addr, &addr_len);
  if (client_sock < 0) {
    perror("accept() failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected.\n");

  // Receive a message from the client
  bytes_read = recv(client_sock, buffer, MAX_BUFFER, 0);
  if (bytes_read < 0) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  printf("Message received from client: %s\n", buffer);

  // Send a response to the client
  bytes_sent = send(client_sock, "Hello from server!", strlen("Hello from server!"), 0);
  if (bytes_sent < 0) {
    perror("send() failed");
    exit(EXIT_FAILURE);
  }

  printf("Message sent to client.\n");

  // Close the connection
  close(client_sock);

  return 0;
}