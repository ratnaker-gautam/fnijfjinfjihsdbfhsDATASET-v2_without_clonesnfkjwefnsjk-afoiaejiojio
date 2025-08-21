//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main() {
  int sockfd;
  char recvbuf[1024];
  char sendbuf[1024];
  struct sockaddr_in servaddr;

  // Step 1: Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Step 2: Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Step 3: Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Step 4: Receive the welcome message
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 5: Send the USER command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "USER username@example.com\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 6: Receive the USER response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 7: Send the PASS command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "PASS password\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 8: Receive the PASS response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 9: Send the STAT command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "STAT\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 10: Receive the STAT response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 11: Send the LIST command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "LIST\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 12: Receive the LIST response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 13: Send the RETR command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "RETR 1\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 14: Receive the RETR response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 15: Send the DELE command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "DELE 1\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 16: Receive the DELE response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 17: Send the QUIT command
  memset(sendbuf, 0, sizeof(sendbuf));
  strcpy(sendbuf, "QUIT\r\n");
  if (send(sockfd, sendbuf, strlen(sendbuf), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Step 18: Receive the QUIT response
  memset(recvbuf, 0, sizeof(recvbuf));
  if (recv(sockfd, recvbuf, sizeof(recvbuf), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Step 19: Close the socket
  close(sockfd);

  return 0;
}