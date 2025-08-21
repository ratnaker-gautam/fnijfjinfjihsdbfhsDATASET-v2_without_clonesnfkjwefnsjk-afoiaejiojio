//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];
  int recv_len;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // Send a HELO message
  send(sock, "HELO EmailClientExtravaganza\r\n", 19, 0);

  // Receive the greeting
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the greeting
  printf("%s\n", buffer);

  // Send a MAIL FROM command
  send(sock, "MAIL FROM: <your_email_address@example.com>\r\n", 24, 0);

  // Receive the response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send a RCPT TO command
  send(sock, "RCPT TO: <recipient_email_address@example.com>\r\n", 24, 0);

  // Receive the response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send a DATA command
  send(sock, "DATA\r\n", 5, 0);

  // Receive the response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send the email body
  send(sock, "Hello, this is an email sent using the C Email Client Extravaganza!\r\n", 43, 0);

  // Receive the response
  recv_len = recv(sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("%s\n", buffer);

  // Send a QUIT command
  send(sock, "QUIT\r\n", 5, 0);

  // Close the socket
  close(sock);

  return 0;
}