//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <server> <username> <password>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *server = argv[1];
  char *username = argv[2];
  char *password = argv[3];

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(IMAP_PORT);
  inet_pton(AF_INET, server, &server_addr.sin_addr);

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  char buf[1024];
  int n;

  // Receive welcome message
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send LOGIN command
  sprintf(buf, "LOGIN %s %s\r\n", username, password);
  n = send(sockfd, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive LOGIN response
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if LOGIN was successful
  if (strncmp(buf, "+OK", 3) != 0) {
    printf("LOGIN failed: %s\n", buf);
    return EXIT_FAILURE;
  }

  // Send LIST command
  sprintf(buf, "LIST \"\"\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive LIST response
  while ((n = recv(sockfd, buf, sizeof(buf), 0)) > 0) {
    printf("%s", buf);
  }
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Send LOGOUT command
  sprintf(buf, "LOGOUT\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  close(sockfd);

  return EXIT_SUCCESS;
}