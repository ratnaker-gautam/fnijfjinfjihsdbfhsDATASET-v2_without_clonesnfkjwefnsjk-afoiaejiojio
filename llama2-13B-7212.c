//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define HOST "localhost"

int main(void) {
  int sock;
  struct sockaddr_in server_addr;
  char buffer[256];
  int recv_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr(HOST);
  server_addr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connect failed");
    exit(1);
  }

  // Send a hello message
  send(sock, "Hello, server!", 13, 0);

  // Receive a response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("Receive failed");
    exit(1);
  }

  // Print the response
  printf("Server said: %s\n", buffer);

  // Send another message
  send(sock, "How are you?", 12, 0);

  // Receive another response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("Receive failed");
    exit(1);
  }

  // Print the response
  printf("Server said: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}