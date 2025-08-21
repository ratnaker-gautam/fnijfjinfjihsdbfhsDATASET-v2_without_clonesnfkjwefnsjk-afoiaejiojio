//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: intelligent
// C Socket Programming Example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
  // Initialize variables
  int sock, conn_sock;
  struct sockaddr_in server, client;
  char buffer[1024];
  int n;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("Socket creation failed");
    exit(1);
  }

  // Initialize server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);

  // Bind the socket to the server address
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Bind failed");
    exit(1);
  }

  // Listen to the socket
  listen(sock, 3);
  printf("Server listening on port %d\n", 8080);

  // Accept a connection
  conn_sock = accept(sock, (struct sockaddr *)&client, &n);
  if (conn_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  // Receive data from the client
  n = read(conn_sock, buffer, 1024);
  if (n < 0) {
    perror("Read failed");
    exit(1);
  }
  printf("Client sent: %s\n", buffer);

  // Send data to the client
  n = write(conn_sock, "Hello, client!", 13);
  if (n < 0) {
    perror("Write failed");
    exit(1);
  }

  // Close the socket
  close(conn_sock);
  close(sock);
  return 0;
}