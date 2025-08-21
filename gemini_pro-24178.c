//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
  // Check if the user has provided enough arguments.
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <hostname> <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Connect to the FTP server.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send the USER command.
  char buffer[BUFFER_SIZE];
  sprintf(buffer, "USER anonymous\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the FTP server.
  memset(buffer, 0, BUFFER_SIZE);
  if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response is positive.
  if (strncmp(buffer, "331", 3) != 0) {
    fprintf(stderr, "FTP server did not accept the USER command.\n");
    return EXIT_FAILURE;
  }

  // Send the PASS command.
  sprintf(buffer, "PASS anonymous@example.com\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the FTP server.
  memset(buffer, 0, BUFFER_SIZE);
  if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response is positive.
  if (strncmp(buffer, "230", 3) != 0) {
    fprintf(stderr, "FTP server did not accept the PASS command.\n");
    return EXIT_FAILURE;
  }

  // Send the TYPE command.
  sprintf(buffer, "TYPE I\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the FTP server.
  memset(buffer, 0, BUFFER_SIZE);
  if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response is positive.
  if (strncmp(buffer, "200", 3) != 0) {
    fprintf(stderr, "FTP server did not accept the TYPE command.\n");
    return EXIT_FAILURE;
  }

  // Send the RETR command.
  sprintf(buffer, "RETR %s\r\n", argv[2]);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the response from the FTP server.
  memset(buffer, 0, BUFFER_SIZE);
  if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Check if the response is positive.
  if (strncmp(buffer, "150", 3) != 0) {
    fprintf(stderr, "FTP server did not accept the RETR command.\n");
    return EXIT_FAILURE;
  }

  // Receive the file data.
  FILE *fp = fopen(argv[2], "wb");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  while (1) {
    memset(buffer, 0, BUFFER_SIZE);
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) == -1) {
      perror("recv");
      return EXIT_FAILURE;
    }

    if (strncmp(buffer, "226", 3) == 0) {
      break;
    }

    if (fwrite(buffer, 1, strlen(buffer), fp) != strlen(buffer)) {
      perror("fwrite");
      return EXIT_FAILURE;
    }
  }

  fclose(fp);

  // Send the QUIT command.
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}