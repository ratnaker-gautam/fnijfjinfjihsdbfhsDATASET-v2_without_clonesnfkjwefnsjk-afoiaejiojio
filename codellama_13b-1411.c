//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: peaceful
/*
 * Unique C Client Server Application Example Program
 *
 * This program demonstrates a simple client-server application where the
 * client sends a message to the server, and the server responds with a
 * message. The client and server are implemented using TCP sockets.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080
#define MAX_MESSAGE_LENGTH 256

int main(int argc, char *argv[]) {
  // Check for correct number of arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <server_address>\n", argv[0]);
    exit(1);
  }

  // Create a TCP socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    exit(1);
  }

  // Send a message to the server
  char message[] = "Hello, world!";
  if (send(sock, message, strlen(message), 0) < 0) {
    perror("send() failed");
    exit(1);
  }

  // Receive a message from the server
  char buffer[MAX_MESSAGE_LENGTH];
  if (recv(sock, buffer, MAX_MESSAGE_LENGTH, 0) < 0) {
    perror("recv() failed");
    exit(1);
  }

  // Print the received message
  printf("Received message from server: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}