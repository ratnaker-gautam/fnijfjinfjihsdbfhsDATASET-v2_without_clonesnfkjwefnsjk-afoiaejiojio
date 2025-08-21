//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define IMAP_PORT 143
#define IMAP_OK "OK"

void print_usage(char *argv[]) {
  fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
  exit(1);
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    print_usage(argv);
  }

  char *server = argv[1];
  char *username = argv[2];
  char *password = argv[3];

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(IMAP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(server);
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Read the welcome message
  char buf[1024];
  int n = read(sockfd, buf, sizeof(buf));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  buf[n] = '\0';
  if (strncmp(buf, IMAP_OK, strlen(IMAP_OK)) != 0) {
    fprintf(stderr, "Error: %s\n", buf);
    exit(1);
  }

  // Login
  snprintf(buf, sizeof(buf), "A001 LOGIN %s %s\r\n", username, password);
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    exit(1);
  }
  n = read(sockfd, buf, sizeof(buf));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  buf[n] = '\0';
  if (strncmp(buf, IMAP_OK, strlen(IMAP_OK)) != 0) {
    fprintf(stderr, "Error: %s\n", buf);
    exit(1);
  }

  // List the mailboxes
  snprintf(buf, sizeof(buf), "A002 LIST \"\" *\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    exit(1);
  }
  n = read(sockfd, buf, sizeof(buf));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  buf[n] = '\0';
  if (strncmp(buf, IMAP_OK, strlen(IMAP_OK)) != 0) {
    fprintf(stderr, "Error: %s\n", buf);
    exit(1);
  }

  // Print the mailboxes
  char *p = buf;
  while (*p) {
    if (strncmp(p, "A002 OK ", strlen("A002 OK ")) == 0) {
      p += strlen("A002 OK ");
      char *q = p;
      while (*q && *q != '\r' && *q != '\n') {
        q++;
      }
      *q = '\0';
      printf("%s\n", p);
      p = q + 2;
    } else {
      p++;
    }
  }

  // Logout
  snprintf(buf, sizeof(buf), "A003 LOGOUT\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    exit(1);
  }
  n = read(sockfd, buf, sizeof(buf));
  if (n == -1) {
    perror("read");
    exit(1);
  }
  buf[n] = '\0';
  if (strncmp(buf, IMAP_OK, strlen(IMAP_OK)) != 0) {
    fprintf(stderr, "Error: %s\n", buf);
    exit(1);
  }

  // Close the socket
  close(sockfd);

  return 0;
}