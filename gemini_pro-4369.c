//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define FTP_PORT 21

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the FTP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(FTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the USER command
  char buf[1024];
  sprintf(buf, "USER anonymous\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the PASS command
  sprintf(buf, "PASS anonymous@example.com\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the LIST command
  sprintf(buf, "LIST\r\n");
  if (send(sockfd, buf, strlen(buf), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the server's response
  while (recv(sockfd, buf, sizeof(buf), 0) > 0) {
    printf("%s", buf);
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}