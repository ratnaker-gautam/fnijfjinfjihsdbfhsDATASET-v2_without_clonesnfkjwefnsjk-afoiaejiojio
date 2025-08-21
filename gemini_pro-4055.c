//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: paranoid
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "arpa/inet.h"
#include "sys/socket.h"

int main() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[256];
  FILE* fp;

  // Open a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  portno = 80;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(portno);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send a request to the server
  fp = fopen("request.txt", "r");
  int bytes_sent;
  while ((bytes_sent = fread(buffer, sizeof(char), sizeof(buffer), fp)) > 0) {
    send(sockfd, buffer, bytes_sent, 0);
  }
  fclose(fp);

  // Receive a response from the server
  fp = fopen("response.txt", "w");
  int bytes_received;
  while ((bytes_received = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
    fwrite(buffer, sizeof(char), bytes_received, fp);
  }
  fclose(fp);

  // Close the socket
  close(sockfd);

  return 0;
}