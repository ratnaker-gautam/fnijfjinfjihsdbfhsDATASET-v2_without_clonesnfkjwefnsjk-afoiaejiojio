//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: innovative
/*
 * TCP/IP Programming Example
 *
 * This program establishes a connection with a remote server
 * and sends a message to it. It then waits for a response
 * from the server and prints it to the console.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
  int sock;
  struct sockaddr_in server;
  char buf[BUF_SIZE];
  char *msg = "Hello, World!";
  int bytes_sent, bytes_recv;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Failed to create socket");
    exit(1);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  server.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Failed to connect to server");
    exit(1);
  }

  // Send a message to the server
  bytes_sent = send(sock, msg, strlen(msg), 0);
  if (bytes_sent < 0) {
    perror("Failed to send message");
    exit(1);
  }

  // Wait for a response from the server
  bytes_recv = recv(sock, buf, BUF_SIZE, 0);
  if (bytes_recv < 0) {
    perror("Failed to receive response");
    exit(1);
  }

  // Print the response
  printf("Response from server: %s\n", buf);

  // Close the socket
  close(sock);

  return 0;
}