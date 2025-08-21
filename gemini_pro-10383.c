//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];
  int addrlen = sizeof(cliaddr);

  // Create a TCP socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to a port
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  while (1) {
    if ((newsockfd = accept(sockfd, (struct sockaddr*)&cliaddr, &addrlen)) == -1) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    valread = read(newsockfd, buffer, 1024);
    if (valread == -1) {
      perror("read failed");
      exit(EXIT_FAILURE);
    }

    // Echo the data back to the client
    if (send(newsockfd, buffer, valread, 0) == -1) {
      perror("send failed");
      exit(EXIT_FAILURE);
    }

    // Close the connection with the client
    close(newsockfd);
  }

  // Close the server socket
  close(sockfd);

  return 0;
}