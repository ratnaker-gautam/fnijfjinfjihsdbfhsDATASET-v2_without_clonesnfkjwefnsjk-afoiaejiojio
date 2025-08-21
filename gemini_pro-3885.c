//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: creative
// The Bottomless Pit. A TCP server that consumes anything and everything.

#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  // Create a socket for listening for incoming connections.
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address and port number.
  struct sockaddr_in serveraddr;
  memset(&serveraddr, 0, sizeof(serveraddr));
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
  serveraddr.sin_port = htons(8888);

  // Bind the socket to the server address.
  if (bind(listenfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) < 0) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Start listening for incoming connections.
  if (listen(listenfd, SOMAXCONN) < 0) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections and consume their data.
  while (1) {
    // Accept an incoming connection.
    int connfd = accept(listenfd, NULL, NULL);
    if (connfd < 0) {
      perror("accept");
      continue;
    }

    // Receive data from the client.
    char buffer[1024];
    while (1) {
      ssize_t nread = read(connfd, buffer, sizeof(buffer));
      if (nread < 0) {
        perror("read");
        break;
      } else if (nread == 0) {
        // The client has closed the connection.
        break;
      }

      // Do nothing with the data.
    }

    // Close the connection.
    close(connfd);
  }

  // Close the listening socket.
  close(listenfd);

  return EXIT_SUCCESS;
}