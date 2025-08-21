//GEMINI-pro DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  // Establish a socket to communicate with the server

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Define the server's address and port

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error connecting to server");
    exit(EXIT_FAILURE);
  }

  // Send a message to the server

  char *msg = "Hello, world!";
  if (send(sock, msg, strlen(msg), 0) < 0) {
    perror("Error sending message");
    exit(EXIT_FAILURE);
  }

  // Receive a response from the server

  char buf[1024];
  if (recv(sock, buf, sizeof(buf), 0) < 0) {
    perror("Error receiving message");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server

  printf("Response from server: %s\n", buf);

  // Close the socket

  close(sock);

  return 0;
}