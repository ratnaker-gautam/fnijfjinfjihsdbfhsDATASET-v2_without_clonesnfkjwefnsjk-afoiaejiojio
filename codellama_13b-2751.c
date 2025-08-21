//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define FTP_PORT 21
#define FTP_BUFSIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <server_ip>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Get the server's IP address and port
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(FTP_PORT);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send a command to the server
  char buffer[FTP_BUFSIZE];
  sprintf(buffer, "USER anonymous\r\n");
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sock, buffer, FTP_BUFSIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s", buffer);

  // Send a command to the server
  sprintf(buffer, "PASS anonymous\r\n");
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sock, buffer, FTP_BUFSIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s", buffer);

  // Send a command to the server
  sprintf(buffer, "PWD\r\n");
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sock, buffer, FTP_BUFSIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s", buffer);

  // Send a command to the server
  sprintf(buffer, "QUIT\r\n");
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Close the socket
  close(sock);

  return 0;
}