//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>

#define MAXLINE 1024
#define MAXHOST 256
#define SERVER "imap.gmail.com"
#define PORT 993

int main(void) {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char recvline[MAXLINE], hostname[MAXHOST], recvmsg[MAXLINE];
  char recv_buffer[MAXLINE];
  int len;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset((char *) &servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr(SERVER);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
    perror("ERROR connecting");
    exit(EXIT_FAILURE);
  }

  // Get the host name
  gethostname(hostname, MAXHOST);

  // Send login request
  n = send(sockfd, "LOGIN username@gmail.com PASSWORD\r\n", strlen("LOGIN username@gmail.com PASSWORD\r\n"), 0);
  if (n < 0) {
    perror("ERROR sending login request");
    exit(EXIT_FAILURE);
  }

  // Receive response
  n = recv(sockfd, recvline, MAXLINE, 0);
  if (n < 0) {
    perror("ERROR receiving response");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);

  return 0;
}