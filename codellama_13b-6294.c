//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: shocked
/*
 * Unique C Socket Programming Example
 *
 * This program creates a TCP server that listens on port 8080 and
 * accepts incoming connections. It then reads the first line of data
 * from each incoming connection and prints it to the console.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFSIZE 1024

int main() {
  // Create a TCP socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set the socket to reuse the address
  int optval = 1;
  if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
    perror("setsockopt() failed");
    exit(1);
  }

  // Bind the socket to port 8080
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("listen() failed");
    exit(1);
  }

  while (1) {
    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept() failed");
      exit(1);
    }

    // Read the first line of data from the client
    char buf[BUFSIZE];
    memset(buf, 0, BUFSIZE);
    if (read(client_sock, buf, BUFSIZE) < 0) {
      perror("read() failed");
      close(client_sock);
      continue;
    }

    // Print the first line of data to the console
    printf("Received: %s\n", buf);

    // Close the client socket
    close(client_sock);
  }

  // Close the server socket
  close(sock);

  return 0;
}