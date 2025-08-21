//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_MSG_LEN 1024

int main() {
  // Initialize variables
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[MAX_MSG_LEN];
  struct sockaddr_in serv_addr, cli_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the server address
  memset((char *)&serv_addr, 0, sizeof(serv_addr));
  portno = 587;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept incoming connections
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  // Get the message from the client
  memset(buffer, 0, MAX_MSG_LEN);
  recv(newsockfd, buffer, MAX_MSG_LEN, 0);

  // Process the message
  printf("Message received: %s\n", buffer);

  // Send a reply to the client
  memset(buffer, 0, MAX_MSG_LEN);
  strcpy(buffer, "Message received. Acknowledge.");
  send(newsockfd, buffer, strlen(buffer), 0);

  // Close the connection
  close(newsockfd);
  close(sockfd);
  
  return 0;
}