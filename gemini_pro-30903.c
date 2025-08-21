//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  char server_ip[] = "127.0.0.1";
  int server_port = 21;
  struct sockaddr_in server_addr;
  int sockfd;
  char command[100];
  char response[1024];
  int bytes_received;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Connect to the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(server_port);
  server_addr.sin_addr.s_addr = inet_addr(server_ip);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Receive the welcome message
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  // Login to the server
  strcpy(command, "USER anonymous\r\n");
  if (send(sockfd, command, strlen(command), 0) == -1) {
    perror("send");
    exit(1);
  }
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  strcpy(command, "PASS password\r\n");
  if (send(sockfd, command, strlen(command), 0) == -1) {
    perror("send");
    exit(1);
  }
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  // List the files in the current directory
  strcpy(command, "LIST\r\n");
  if (send(sockfd, command, strlen(command), 0) == -1) {
    perror("send");
    exit(1);
  }
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  // Download a file
  strcpy(command, "RETR file.txt\r\n");
  if (send(sockfd, command, strlen(command), 0) == -1) {
    perror("send");
    exit(1);
  }
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  // Quit the server
  strcpy(command, "QUIT\r\n");
  if (send(sockfd, command, strlen(command), 0) == -1) {
    perror("send");
    exit(1);
  }
  bytes_received = recv(sockfd, response, sizeof(response), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }
  printf("%s\n", response);

  // Close the socket
  close(sockfd);

  return 0;
}