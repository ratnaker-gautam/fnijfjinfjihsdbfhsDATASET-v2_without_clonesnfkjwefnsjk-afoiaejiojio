//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define FTP_PORT 21

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(FTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send the USER command
  char *user = "USER username\r\n";
  if (send(sockfd, user, strlen(user), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  char buf[1024];
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send the PASS command
  char *pass = "PASS password\r\n";
  if (send(sockfd, pass, strlen(pass), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send the LIST command
  char *list = "LIST\r\n";
  if (send(sockfd, list, strlen(list), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  while (recv(sockfd, buf, sizeof(buf), 0) > 0) {
    printf("%s", buf);
  }

  // Close the socket
  close(sockfd);

  return 0;
}