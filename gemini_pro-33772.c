//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFFER_SIZE 4096

int main(int argc, char **argv) {
  if (argc < 3) {
    printf("Usage: %s <server> <username> <password>\n", argv[0]);
    return 1;
  }

  struct sockaddr_in server_addr;
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 2;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 3;
  }

  char buffer[BUFFER_SIZE];
  char command[BUFFER_SIZE];
  int bytes_received;
  
  // ### Hello ###
  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 4;
  }

  printf("hello: %s\n", buffer);
  
  // ### User ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "USER %s\r\n", argv[2]);
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 5;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 6;
  }

  printf("user: %s\n", buffer);
  
  // ### Pass ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "PASS %s\r\n", argv[3]);
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 7;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 8;
  }

  printf("pass: %s\n", buffer);
  
  // ### Stat ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "STAT\r\n");
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 9;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 10;
  }

  printf("stat: %s\n", buffer);
  
  // ### List ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "LIST\r\n");
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 11;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 12;
  }

  printf("list: %s\n", buffer);
  
  // ### Retr ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "RETR 1\r\n");
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 13;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 14;
  }

  printf("retr: %s\n", buffer);
  
  // ### Quit ###
  memset(command, 0, sizeof(command));
  snprintf(command, sizeof(command), "QUIT\r\n");
  bytes_received = send(sockfd, command, strlen(command), 0);
  if (bytes_received < 0) {
    perror("send");
    return 15;
  }

  memset(buffer, 0, sizeof(buffer));
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("recv");
    return 16;
  }

  printf("quit: %s\n", buffer);

  close(sockfd);
  
  return 0;
}