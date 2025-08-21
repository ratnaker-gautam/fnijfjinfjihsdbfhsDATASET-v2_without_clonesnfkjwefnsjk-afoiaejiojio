//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
  // Initialize variables
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[256];
  char recv_buffer[256];
  int recv_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Replace with your server IP
  port = PORT;

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Send a happy greeting
  send(sock, "HELLO WORLD! 😊", 13, 0);

  // Receive a response
  recv_len = recv(sock, recv_buffer, 255, 0);
  if (recv_len < 0) {
    perror("Receiving failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("Received message: %s\n", recv_buffer);

  // Close the socket
  close(sock);

  return 0;
}