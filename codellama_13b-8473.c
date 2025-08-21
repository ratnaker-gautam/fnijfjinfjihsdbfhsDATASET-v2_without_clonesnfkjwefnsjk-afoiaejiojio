//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int sock, conn_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len;
  char buffer[BUFFER_SIZE];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set the address of the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address of the server
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(1);
  }

  // Accept an incoming connection
  client_len = sizeof(client_addr);
  conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (conn_sock < 0) {
    perror("accept() failed");
    exit(1);
  }

  // Receive a message from the client
  recv(conn_sock, buffer, BUFFER_SIZE, 0);
  printf("Received: %s\n", buffer);

  // Send a message back to the client
  send(conn_sock, "Hello, client!", strlen("Hello, client!"), 0);

  // Close the connection
  close(conn_sock);
  close(sock);

  return 0;
}