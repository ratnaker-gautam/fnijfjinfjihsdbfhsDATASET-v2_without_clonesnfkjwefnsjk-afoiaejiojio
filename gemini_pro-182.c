//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#define PORT 21
#define BUFLEN 1024

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "USAGE: %s HOSTNAME FILENAME\n", argv[0]);
    exit(1);
  }

  char *hostname = argv[1];
  char *filename = argv[2];

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(hostname);

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("ERROR: socket() failed");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("ERROR: connect() failed");
    exit(1);
  }

  char buffer[BUFLEN];
  int received;

  // Send USER command
  snprintf(buffer, BUFLEN, "USER anonymous\r\n");
  write(sockfd, buffer, strlen(buffer));
  received = read(sockfd, buffer, BUFLEN);
  printf("%.*s", received, buffer);

  // Send PASS command
  snprintf(buffer, BUFLEN, "PASS example@example.com\r\n");
  write(sockfd, buffer, strlen(buffer));
  received = read(sockfd, buffer, BUFLEN);
  printf("%.*s", received, buffer);

  // Send TYPE command
  snprintf(buffer, BUFLEN, "TYPE I\r\n");
  write(sockfd, buffer, strlen(buffer));
  received = read(sockfd, buffer, BUFLEN);
  printf("%.*s", received, buffer);

  // Send RETR command
  snprintf(buffer, BUFLEN, "RETR %s\r\n", filename);
  write(sockfd, buffer, strlen(buffer));
  received = read(sockfd, buffer, BUFLEN);
  printf("%.*s", received, buffer);

  // Open file for writing
  int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) {
    perror("ERROR: open() failed");
    close(sockfd);
    exit(1);
  }

  // Receive file data and write to file
  while ((received = read(sockfd, buffer, BUFLEN)) > 0) {
    write(fd, buffer, received);
  }
  if (received == -1) {
    perror("ERROR: read() failed");
    close(fd);
    close(sockfd);
    exit(1);
  }

  // Close file and socket
  close(fd);
  close(sockfd);

  return 0;
}