//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024] = {0};
  char *hello = "Hello from server";
  
  //Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }
  
  //Configure server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  
  //Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding socket");
    exit(EXIT_FAILURE);
  }
  
  //Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening");
    exit(EXIT_FAILURE);
  }
  
  //Accept connection
  int len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(EXIT_FAILURE);
  }
  
  //Receive message from client
  valread = read(newsockfd, buffer, 1024);
  if (valread < 0) {
    perror("Error reading from client");
    exit(EXIT_FAILURE);
  }
  
  //Send message to client
  send(newsockfd, hello, strlen(hello), 0);
  
  //Close sockets
  close(sockfd);
  close(newsockfd);
  
  return 0;
}