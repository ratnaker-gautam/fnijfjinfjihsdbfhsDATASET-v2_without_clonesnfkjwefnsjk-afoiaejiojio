//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/ioctl.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  struct sockaddr_in server;
  int sockfd, optval;
  unsigned short port = 80; // for HTTP

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <ip address>\n", argv[0]);
    exit(1);
  }

  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(argv[1]);
  server.sin_port = htons(port);

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval))) {
    perror("setsockopt");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Error connecting");
    exit(1);
  }

  char buffer[BUFFER_SIZE];
  while (1) {
    int n = read(sockfd, buffer, BUFFER_SIZE);
    if (n < 0) {
      perror("Error reading from socket");
      exit(1);
    }
    if (n == 0) {
      break;
    }
    printf("%s", buffer);
  }

  return 0;
}