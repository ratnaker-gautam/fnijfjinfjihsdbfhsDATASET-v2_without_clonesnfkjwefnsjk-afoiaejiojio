//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sockfd, valread, addrlen;
  struct sockaddr_in serv_addr;
  char buffer[1024];

  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return 1;
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket failed");
    return 1;
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
  serv_addr.sin_port = htons(PORT);

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  while (1) {
    valread = read(sockfd, buffer, sizeof(buffer));
    if (valread < 0) {
      perror("read failed");
      return 1;
    } else if (valread == 0) {
      break;
    }

    printf("%s", buffer);
  }

  close(sockfd);

  return 0;
}