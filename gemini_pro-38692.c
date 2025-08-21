//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  // Create a listening socket
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd == -1) {
    perror("socket");
    return 1;
  }

  // Bind the socket to the port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);
  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(listenfd, 10) == -1) {
    perror("listen");
    return 1;
  }

  // Accept incoming connections
  while (1) {
    struct sockaddr_in clientaddr;
    socklen_t len = sizeof(clientaddr);
    int connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &len);
    if (connfd == -1) {
      perror("accept");
      continue;
    }

    // Print the client's IP address
    printf("Client connected from %s\n", inet_ntoa(clientaddr.sin_addr));

    // Read the client's request
    char request[1024];
    int n = read(connfd, request, sizeof(request));
    if (n == -1) {
      perror("read");
      close(connfd);
      continue;
    }

    // Parse the client's request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Print the client's request
    printf("Client request: %s %s %s\n", method, path, version);

    // Forward the client's request to the server
    int serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd == -1) {
      perror("socket");
      close(connfd);
      continue;
    }

    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serveraddr.sin_port = htons(80);
    if (connect(serverfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
      perror("connect");
      close(connfd);
      close(serverfd);
      continue;
    }

    // Send the client's request to the server
    if (write(serverfd, request, n) == -1) {
      perror("write");
      close(connfd);
      close(serverfd);
      continue;
    }

    // Read the server's response
    char response[1024];
    n = read(serverfd, response, sizeof(response));
    if (n == -1) {
      perror("read");
      close(connfd);
      close(serverfd);
      continue;
    }

    // Send the server's response to the client
    if (write(connfd, response, n) == -1) {
      perror("write");
      close(connfd);
      close(serverfd);
      continue;
    }

    // Close the client and server connections
    close(connfd);
    close(serverfd);
  }

  // Close the listening socket
  close(listenfd);

  return 0;
}