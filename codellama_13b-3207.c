//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: configurable
// imap_client.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 143
#define BUF_SIZE 1024

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <host> <username>\n", argv[0]);
    return 1;
  }

  char *host = argv[1];
  char *username = argv[2];

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(host);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the login credentials
  char buf[BUF_SIZE];
  snprintf(buf, BUF_SIZE, "%s\n", username);
  if (send(sock, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sock, buf, BUF_SIZE, 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("Server response: %s\n", buf);

  // Close the socket
  close(sock);

  return 0;
}