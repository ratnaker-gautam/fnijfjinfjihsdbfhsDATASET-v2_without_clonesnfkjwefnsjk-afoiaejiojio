//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno, n;
  struct sockaddr_in serv_addr;
  char buf[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  portno = 110;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serv_addr.sin_port = htons(portno);

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    exit(1);
  }

  printf("Connected to POP3 server.\n");

  while (1) {
    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    if (strstr(buf, "OK\r\n")!= NULL) {
      printf("Message received:\n");
      printf("%s\n", buf);
      break;
    }
  }

  printf("Disconnected from POP3 server.\n");

  close(sockfd);

  return 0;
}