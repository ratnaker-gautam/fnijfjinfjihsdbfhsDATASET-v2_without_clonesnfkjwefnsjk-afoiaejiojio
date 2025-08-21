//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

struct client {
  char name[256];
  int sockfd;
};

struct server {
  int sockfd;
  struct sockaddr_in addr;
};

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <server address>\n", argv[0]);
    return 1;
  }

  char *addr = argv[1];
  int port = 8080;

  // Create a client socket
  int clientfd = socket(AF_INET, SOCK_STREAM, 0);
  if (clientfd == -1) {
    perror("socket");
    return 1;
  }

  // Set up the server address
  struct sockaddr_in serveraddr;
  memset(&serveraddr, 0, sizeof(serveraddr));
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_port = htons(port);
  if (inet_pton(AF_INET, addr, &serveraddr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  // Connect to the server
  if (connect(clientfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
    perror("connect");
    return 1;
  }

  // Send a message to the server
  char *msg = "Hello from the client!";
  if (send(clientfd, msg, strlen(msg), 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive a message from the server
  char buf[256];
  if (recv(clientfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return 1;
  }

  // Print the message from the server
  printf("%s\n", buf);

  // Close the client socket
  close(clientfd);

  return 0;
}