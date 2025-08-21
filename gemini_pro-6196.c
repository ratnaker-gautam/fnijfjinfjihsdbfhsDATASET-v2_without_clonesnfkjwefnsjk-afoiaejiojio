//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Introspection: Let's reflect on what we're doing.
// We're creating a simple echo server using sockets.
// So, we'll need a socket, a way to bind it to an address and port,
// and a way to listen for incoming connections.

int main() {
  // Introspection: First, we need to create a socket.
  // We'll use the socket() function for this.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket()");
    return -1;
  }

  // Introspection: Now, we need to bind the socket to an address and port.
  // We'll use the bind() function for this.
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(8080);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind()");
    return -1;
  }

  // Introspection: Finally, we need to listen for incoming connections.
  // We'll use the listen() function for this.
  if (listen(sockfd, 5) < 0) {
    perror("listen()");
    return -1;
  }

  // Introspection: Now, we're ready to accept incoming connections.
  // We'll use the accept() function for this.
  int connfd;
  struct sockaddr_in cli_addr;
  socklen_t cli_len = sizeof(cli_addr);

  while ((connfd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len)) > 0) {
    // Introspection: We've got a connection!
    // Now, we need to read data from the client.
    char buffer[1024];
    int nread;

    while ((nread = read(connfd, buffer, sizeof(buffer))) > 0) {
      // Introspection: We've got data!
      // Now, we need to write it back to the client.
      if (write(connfd, buffer, nread) < 0) {
        perror("write()");
        return -1;
      }
    }

    // Introspection: The client has closed the connection.
    // We need to close our end of the connection.
    close(connfd);
  }

  // Introspection: We're done!
  // Now, we need to close the socket.
  close(sockfd);

  return 0;
}