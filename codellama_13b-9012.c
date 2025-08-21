//Code Llama-13B DATASET v1.0 Category: Networking ; Style: light-weight
/*
 * A lightweight C Networking example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a message to the server
  char msg[] = "Hello, server!";
  send(sock, msg, strlen(msg), 0);

  // Receive a message from the server
  char buffer[1024];
  int n = recv(sock, buffer, 1024, 0);
  if (n < 0) {
    perror("Error receiving message");
    exit(1);
  }

  // Print the message
  printf("Message from server: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}