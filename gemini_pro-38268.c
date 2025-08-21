//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 12345
#define MAXLINE 1024

int main() {
  int sockfd, newsockfd, n;
  char recvline[MAXLINE + 1];
  struct sockaddr_in servaddr, cliaddr;

  // Open a TCP socket with IPv4
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket error");
    exit(1);
  }

  // Set the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind error");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 10) < 0) {
    perror("listen error");
    exit(1);
  }

  // Accept an incoming connection
  while (1) {
    socklen_t len = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) < 0) {
      perror("accept error");
      exit(1);
    }

    // Read from the client
    while ((n = read(newsockfd, recvline, MAXLINE)) > 0) {
      recvline[n] = '\0'; // Null-terminate the string
      printf("Received from client: %s", recvline);

      // Write back to the client
      if (write(newsockfd, recvline, n) < 0) {
        perror("write error");
        exit(1);
      }
    }

    // Close the connection
    close(newsockfd);
  }

  // Close the server socket
  close(sockfd);

  return 0;
}