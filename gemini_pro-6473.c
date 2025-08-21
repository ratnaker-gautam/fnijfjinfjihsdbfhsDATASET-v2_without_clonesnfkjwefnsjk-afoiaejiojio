//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[])
{
  // Step into the POP3 adventure!
  int sockfd, n;
  char buffer[1024];
  struct sockaddr_in serv_addr;

  if (argc != 3) {
    printf("Usage: %s <IP address> <username>\n", argv[0]);
    exit(1);
  }

  // Greetings, POP3 server!
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(POP3_PORT);
  if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  // Let's connect!
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Ready for the first response.
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Time to identify ourselves.
  sprintf(buffer, "USER %s\r\n", argv[2]);
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Retrieve our welcome message.
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Let's retrieve the list of messages.
  sprintf(buffer, "LIST\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Display the message list.
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }
  printf("%s", buffer);

  // Retrieve the first message.
  sprintf(buffer, "RETR 1\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Display the message.
  while ((n = read(sockfd, buffer, sizeof(buffer))) > 0) {
    printf("%s", buffer);
  }
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Time to say goodbye.
  sprintf(buffer, "QUIT\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Close the socket.
  close(sockfd);

  // Mission accomplished!
  return 0;
}