//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock;
  struct sockaddr_in server_addr;
  char buffer[256];
  int recv_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Use loopback address
  server_addr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Send a greeting message
  send(sock, "Hello, client!", 13, 0);

  // Receive a message from the client
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("Recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the received message
  printf("Received message: %s\n", buffer);

  // Send a response message
  send(sock, "You said: %s\n", buffer, 0);

  // Close the socket
  close(sock);

  return 0;
}