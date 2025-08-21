//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Declare the variables
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set the server address
  bzero((char *)&serv_addr, sizeof(serv_addr));
  portno = 5000;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("ERROR on listen");
    exit(1);
  }

  // Accept a connection
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Read from the client
  while (1) {
    bzero(buffer, 256);
    if (read(newsockfd, buffer, 255) < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }
    printf("Client: %s\n", buffer);

    // Write to the client
    bzero(buffer, 256);
    fgets(buffer, 255, stdin);
    if (write(newsockfd, buffer, strlen(buffer)) < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }
  }

  // Close the socket
  close(newsockfd);
  close(sockfd);

  return 0;
}