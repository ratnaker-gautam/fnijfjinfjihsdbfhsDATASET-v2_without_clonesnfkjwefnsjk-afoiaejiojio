//GEMINI-pro DATASET v1.0 Category: Networking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket and set it up for TCP networking.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an IP address and port.
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(1234);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections.
  if (listen(sockfd, 10) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection.
  int clientfd;
  struct sockaddr_in clientaddr;
  socklen_t clientaddrlen = sizeof(clientaddr);
  if ((clientfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientaddrlen)) < 0) {
    perror("accept");
    exit(1);
  }

  // Read data from the client.
  char buffer[1024];
  int bytes_read;
  while (1) {
    bytes_read = read(clientfd, buffer, sizeof(buffer));
    if (bytes_read == 0) {
      // The client has closed the connection.
      break;
    } else if (bytes_read < 0) {
      // An error occurred while reading from the client.
      perror("read");
      break;
    }

    // Write the data back to the client.
    if (write(clientfd, buffer, bytes_read) < 0) {
      // An error occurred while writing to the client.
      perror("write");
      break;
    }
  }

  // Close the client connection.
  close(clientfd);

  // Close the server socket.
  close(sockfd);

  return 0;
}