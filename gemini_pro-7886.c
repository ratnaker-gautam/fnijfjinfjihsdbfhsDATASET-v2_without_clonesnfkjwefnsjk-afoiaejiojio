//GEMINI-pro DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFLEN 1024

int main() {
  int sockfd, newsockfd, portno, n;
  char buffer[BUFLEN];
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set server address and port number
  memset((char *)&serv_addr, 0, sizeof(serv_addr));
  portno = 5000;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept an incoming connection
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Send a message to the client
  strcpy(buffer, "Hello from server!");
  n = write(newsockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error writing to socket");
    exit(1);
  }

  // Receive a message from the client
  memset(buffer, 0, BUFLEN);
  n = read(newsockfd, buffer, BUFLEN - 1);
  if (n < 0) {
    perror("Error reading from socket");
    exit(1);
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}