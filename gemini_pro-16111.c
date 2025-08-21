//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[])
{
  int sockfd, newsockfd, err;
  socklen_t len;
  char buffer[1024];
  struct sockaddr_in servaddr, cliaddr;

  if (argc != 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr(argv[1]);

  err = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  if (err == -1) {
    perror("Error connecting to server");
    exit(EXIT_FAILURE);
  }

  while (1) {
    memset(buffer, 0, sizeof(buffer));
    printf("Enter a message: ");
    fgets(buffer, sizeof(buffer), stdin);

    err = write(sockfd, buffer, strlen(buffer));
    if (err == -1) {
      perror("Error writing to server");
      exit(EXIT_FAILURE);
    }

    memset(buffer, 0, sizeof(buffer));
    err = read(sockfd, buffer, sizeof(buffer));
    if (err == -1) {
      perror("Error reading from server");
      exit(EXIT_FAILURE);
    }

    printf("Server response: %s\n", buffer);
  }

  close(sockfd);
  return 0;
}