//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: optimized
/*
 * A unique C TCP/IP Programming example program in an optimized style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  // Create a TCP socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set the address information for the server
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    exit(1);
  }

  // Send a request to the server
  char request[] = "GET / HTTP/1.1\r\nHost: localhost:8080\r\n\r\n";
  if (send(sock, request, strlen(request), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Receive the response from the server
  char response[1024];
  int bytes_received = recv(sock, response, 1024, 0);
  if (bytes_received < 0) {
    perror("recv() failed");
    exit(1);
  }

  // Print the response from the server
  printf("%s\n", response);

  // Close the socket
  close(sock);

  return 0;
}