//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: single-threaded
/*
 * Building a SMTP Client example program in a single-threaded style
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 25

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("Usage: %s <host> <message>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Get the address of the SMTP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  // Connect to the SMTP server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the message to the SMTP server
  char buffer[MAX_BUFFER_SIZE];
  snprintf(buffer, MAX_BUFFER_SIZE, "%s\r\n", argv[2]);
  if (send(sock, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Close the socket
  close(sock);

  return 0;
}