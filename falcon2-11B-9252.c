//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT_NUMBER 8080

int main(int argc, char *argv[]) {
  int sockfd, portnum, numbytes;
  struct sockaddr_in server_addr;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s hostname\n", argv[0]);
    exit(0);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    fprintf(stderr, "Error opening socket\n");
    exit(0);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT_NUMBER);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    fprintf(stderr, "Connection failed\n");
    exit(0);
  }

  if (send(sockfd, "GET / HTTP/1.0\r\n\r\n", 54, 0) < 0) {
    fprintf(stderr, "Error sending request\n");
    exit(0);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    fprintf(stderr, "Error binding socket\n");
    exit(0);
  }

  if (listen(sockfd, 1) < 0) {
    fprintf(stderr, "Error listening on socket\n");
    exit(0);
  }

  while (1) {
    portnum = htons(PORT_NUMBER);
    sockfd = accept(sockfd, (struct sockaddr *)&server_addr, (socklen_t*)&numbytes);
    if (sockfd < 0) {
      fprintf(stderr, "Error accepting connection\n");
      exit(0);
    }

    close(sockfd);
    break;
  }

  return 0;
}