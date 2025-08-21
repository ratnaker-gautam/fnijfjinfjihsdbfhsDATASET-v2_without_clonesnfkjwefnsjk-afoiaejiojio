//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143
#define IMAP_WELCOME "OK IMAP4rev1 Server ready\r\n"

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Create a socket connection to the IMAP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(IMAP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Read the IMAP welcome message
  char buf[1024];
  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  if (strcmp(buf, IMAP_WELCOME) != 0) {
    fprintf(stderr, "Invalid IMAP welcome message: %s\n", buf);
    return EXIT_FAILURE;
  }

  // Send the IMAP login command
  char cmd[1024];
  memset(cmd, 0, sizeof(cmd));
  sprintf(cmd, "LOGIN %s %s\r\n", argv[2], argv[3]);
  if (write(sockfd, cmd, strlen(cmd)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Read the IMAP login response
  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  if (strncmp(buf, "+OK LOGIN completed", 18) != 0) {
    fprintf(stderr, "Invalid IMAP login response: %s\n", buf);
    return EXIT_FAILURE;
  }

  // Send the IMAP list command
  memset(cmd, 0, sizeof(cmd));
  sprintf(cmd, "LIST \"\" *\r\n");
  if (write(sockfd, cmd, strlen(cmd)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Read the IMAP list response
  memset(buf, 0, sizeof(buf));
  while (read(sockfd, buf, sizeof(buf)) > 0) {
    printf("%s", buf);
  }

  if (ferror(stdin)) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Send the IMAP logout command
  memset(cmd, 0, sizeof(cmd));
  sprintf(cmd, "LOGOUT\r\n");
  if (write(sockfd, cmd, strlen(cmd)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Read the IMAP logout response
  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  if (strcmp(buf, "+OK LOGOUT completed\r\n") != 0) {
    fprintf(stderr, "Invalid IMAP logout response: %s\n", buf);
    return EXIT_FAILURE;
  }

  // Close the socket connection
  close(sockfd);

  return EXIT_SUCCESS;
}