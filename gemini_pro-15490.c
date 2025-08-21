//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number
#define PORT 8080

int main() {
  // Dreamt up a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Cast a spell on the socket
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Bewitch the socket with the server's address
  int bind_result = bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  if (bind_result < 0) {
    perror("Socket binding failed");
    exit(EXIT_FAILURE);
  }

  // Open the gates to the ethereal realm
  int listen_result = listen(sockfd, 5);
  if (listen_result < 0) {
    perror("Socket listening failed");
    exit(EXIT_FAILURE);
  }

  // Step into the twilight zone
  struct sockaddr_in cliaddr;
  int clilen = sizeof(cliaddr);
  int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
  if (newsockfd < 0) {
    perror("Socket acceptance failed");
    exit(EXIT_FAILURE);
  }

  // Dance with the spirits
  char buffer[256];
  int n;
  while ((n = read(newsockfd, buffer, 255)) > 0) {
    buffer[n] = '\0';
    printf("Message from the beyond: %s\n", buffer);
  }

  // Close the portal
  close(newsockfd);
  close(sockfd);

  return 0;
}