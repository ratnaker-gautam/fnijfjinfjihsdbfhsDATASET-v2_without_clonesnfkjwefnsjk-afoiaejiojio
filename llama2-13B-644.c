//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define HOST "smtp.example.com"

int main(void) {
  int sock;
  struct sockaddr_in server_addr;
  char buffer[1024];
  size_t received;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, HOST, &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // Send the email
  send(sock, "FROM: automated@example.com\r\n", 21, 0);
  send(sock, "TO: recipient@example.com\r\n", 21, 0);
  send(sock, "SUBJECT: Automated Email\r\n", 22, 0);
  send(sock, "Hello, this is an automated email sent from a C program!\r\n", 44, 0);

  // Receive the response
  received = recv(sock, buffer, 1024, 0);
  if (received < 0) {
    perror("recv() failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("Server response: %s\n", buffer);

  // Close the socket
  close(sock);

  return 0;
}