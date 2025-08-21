//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <openssl/sha.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];
  unsigned char hash[SHA_DIGEST_LENGTH];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    return 1;
  }

  // Accept incoming connections
  len = sizeof(cliaddr);
  while ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) >= 0) {
    // Read the message from the client
    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
      perror("read");
      return 1;
    }

    // Calculate the SHA-1 hash of the message
    SHA1((unsigned char *)buffer, strlen(buffer), hash);

    // Send the hash back to the client
    if (write(newsockfd, hash, SHA_DIGEST_LENGTH) < 0) {
      perror("write");
      return 1;
    }

    // Close the connection
    close(newsockfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}