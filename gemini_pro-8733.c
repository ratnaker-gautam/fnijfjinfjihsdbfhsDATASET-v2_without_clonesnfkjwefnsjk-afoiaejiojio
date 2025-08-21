//GEMINI-pro DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, retval;
  struct sockaddr_in servaddr, cliaddr;
  socklen_t clilen;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  retval = bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  if (retval < 0) {
    perror("bind");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  retval = listen(sockfd, 5);
  if (retval < 0) {
    perror("listen");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  clilen = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
  if (newsockfd < 0) {
    perror("accept");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Print the client's IP address and port
  printf("Client connected from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

  // Send a message to the client
  char *message = "Hello from the server!\n";
  retval = send(newsockfd, message, strlen(message), 0);
  if (retval < 0) {
    perror("send");
    close(sockfd);
    close(newsockfd);
    return EXIT_FAILURE;
  }

  // Receive a message from the client
  char buffer[256];
  retval = recv(newsockfd, buffer, sizeof(buffer), 0);
  if (retval < 0) {
    perror("recv");
    close(sockfd);
    close(newsockfd);
    return EXIT_FAILURE;
  }

  // Print the message received from the client
  printf("Message received from client: %s\n", buffer);

  // Close the sockets
  close(sockfd);
  close(newsockfd);

  return EXIT_SUCCESS;
}