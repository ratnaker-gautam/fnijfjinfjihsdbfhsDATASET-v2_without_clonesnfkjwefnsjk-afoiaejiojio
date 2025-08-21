//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define POP3_PORT 110

int main() {
  int sockfd, connfd;
  struct sockaddr_in serv_addr, client_addr;
  char buffer[1024];
  int n, i;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(POP3_PORT));
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(POP3_PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  connfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (connfd == -1) {
    perror("Error accepting connection");
    exit(1);
  }

  // Receive data from the client
  n = recv(connfd, buffer, 1024, 0);
  if (n > 0) {
    // Print the data
    for (i = 0; i < n; i++) {
      printf("%c", buffer[i]);
    }

    // Send data back to the client
    send(connfd, buffer, n, 0);
  }

  // Close the connection
  close(connfd);

  return 0;
}