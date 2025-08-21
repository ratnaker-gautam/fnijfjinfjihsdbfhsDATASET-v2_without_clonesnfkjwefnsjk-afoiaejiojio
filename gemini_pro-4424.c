//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, newsockfd, portno, clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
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
    perror("Error on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);
  clilen = sizeof(cli_addr);

  // Accept a connection
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error on accept");
    exit(1);
  }

  // Send a welcome message to the client
  strcpy(buffer, "Hello, my dear client! I am your loving server.");
  write(newsockfd, buffer, strlen(buffer));

  // Receive a message from the client
  bzero(buffer, 256);
  read(newsockfd, buffer, 255);
  printf("Client says: %s\n", buffer);

  // Send a reply to the client
  strcpy(buffer, "I love you too, my dear client! You are the best!");
  write(newsockfd, buffer, strlen(buffer));

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}