//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: relaxed
/*
 * A simple TCP/IP programming example program in C.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  int sock, conn, bytes_read, client_len;
  char buf[BUFSIZE];
  struct sockaddr_in server, client;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Setup server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d\n", PORT);

  // Accept incoming connections
  client_len = sizeof(client);
  conn = accept(sock, (struct sockaddr *) &client, &client_len);
  if (conn < 0) {
    perror("accept failed");
    exit(1);
  }

  printf("Client connected with IP: %s\n", inet_ntoa(client.sin_addr));

  // Read data from client
  bytes_read = recv(conn, buf, BUFSIZE, 0);
  if (bytes_read < 0) {
    perror("recv failed");
    exit(1);
  }

  printf("Client sent: %s\n", buf);

  // Send data to client
  if (send(conn, "Hello, client!", 13, 0) < 0) {
    perror("send failed");
    exit(1);
  }

  // Close connection
  if (close(conn) < 0) {
    perror("close failed");
    exit(1);
  }

  return 0;
}