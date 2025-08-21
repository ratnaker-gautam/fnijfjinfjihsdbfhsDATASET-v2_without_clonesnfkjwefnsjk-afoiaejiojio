//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define POP3_PORT 110
#define POP3_MAX_LINE 1024

int main(int argc, char *argv[]) {
  // Check arguments
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server> <email>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Connect to the POP3 server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
    fprintf(stderr, "Invalid server address: %s\n", argv[1]);
    return EXIT_FAILURE;
  }
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Receive the welcome message
  char buf[POP3_MAX_LINE];
  if (recv(sockfd, buf, POP3_MAX_LINE, 0) <= 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the USER command
  snprintf(buf, POP3_MAX_LINE, "USER %s\r\n", argv[2]);
  if (send(sockfd, buf, strlen(buf), 0) <= 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the USER response
  if (recv(sockfd, buf, POP3_MAX_LINE, 0) <= 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the PASS command
  snprintf(buf, POP3_MAX_LINE, "PASS %s\r\n", argv[3]);
  if (send(sockfd, buf, strlen(buf), 0) <= 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the PASS response
  if (recv(sockfd, buf, POP3_MAX_LINE, 0) <= 0) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buf);

  // Send the LIST command
  if (send(sockfd, "LIST\r\n", 6, 0) <= 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the LIST response
  while (recv(sockfd, buf, POP3_MAX_LINE, 0) > 0) {
    printf("%s", buf);
  }
  if (ferror(stdout)) {
    perror("stdout");
    return EXIT_FAILURE;
  }

  // Send the QUIT command
  if (send(sockfd, "QUIT\r\n", 6, 0) <= 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}