//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: brave
/*
 * Program: Brave TCP/IP Programming Example
 * Description: This program demonstrates a simple client-server communication over TCP/IP.
 * The client sends a message to the server, and the server responds with a message.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Server details
#define PORT 8080
#define IP_ADDR "127.0.0.1"

// Message sent by the client
#define MSG "Hello, server!"

// Message sent by the server
#define RESP "Hello, client!"

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(IP_ADDR);
  server_addr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send the message to the server
  send(sock, MSG, strlen(MSG), 0);

  // Receive the response from the server
  char buffer[1024];
  int n = recv(sock, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }

  // Print the response
  printf("Response: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}