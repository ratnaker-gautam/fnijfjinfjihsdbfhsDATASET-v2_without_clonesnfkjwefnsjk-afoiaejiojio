//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];
  int bytes_received;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connection failed");
    exit(EXIT_FAILURE);
  }

  // Send a message
  printf("Sending message...\n");
  send(sock, "Hello, server!", 13, 0);

  // Receive a response
  printf("Receiving response...\n");
  bytes_received = recv(sock, buffer, 256, 0);

  // Print the response
  printf("Received message: %s\n", buffer);

  // SHOCKED! 😱
  printf("OMG, I can't believe I received a response! 😱\n");

  // Close the socket
  close(sock);

  return 0;
}