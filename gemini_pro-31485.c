//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define IMAP_PORT 143
#define IMAP_SSL_PORT 993

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *hostname = argv[1];
  char *username = argv[2];

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(IMAP_PORT);
  if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
    fprintf(stderr, "Error: Invalid hostname\n");
    return EXIT_FAILURE;
  }

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    fprintf(stderr, "Error: Could not create socket\n");
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    fprintf(stderr, "Error: Could not connect to server\n");
    return EXIT_FAILURE;
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not receive server response\n");
    return EXIT_FAILURE;
  }

  printf("Server response: %s\n", buffer);

  snprintf(buffer, sizeof(buffer), "LOGIN %s\r\n", username);
  if (send(sockfd, buffer, strlen(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not send login command\n");
    return EXIT_FAILURE;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not receive server response\n");
    return EXIT_FAILURE;
  }

  printf("Server response: %s\n", buffer);

  snprintf(buffer, sizeof(buffer), "LIST \"\"\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not send list command\n");
    return EXIT_FAILURE;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not receive server response\n");
    return EXIT_FAILURE;
  }

  printf("Mailbox list:\n%s\n", buffer);

  snprintf(buffer, sizeof(buffer), "LOGOUT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) <= 0) {
    fprintf(stderr, "Error: Could not send logout command\n");
    return EXIT_FAILURE;
  }

  close(sockfd);

  return EXIT_SUCCESS;
}