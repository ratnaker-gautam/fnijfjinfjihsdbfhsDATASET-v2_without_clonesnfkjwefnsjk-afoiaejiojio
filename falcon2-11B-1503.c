//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 5000

int main() {
  struct sockaddr_in serv_addr;
  int sockfd, valread;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd < 0) {
    printf("ERROR opening socket\n");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);

  if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    printf("ERROR, could not resolve address\n");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    printf("ERROR connecting to server\n");
    exit(1);
  }

  printf("Connected to server\n");

  while (1) {
    valread = read(sockfd, buffer, sizeof(buffer));
    if (valread < 0) {
      printf("ERROR reading from socket\n");
      exit(1);
    } else if (valread == 0) {
      printf("Connection closed by server\n");
      exit(0);
    } else {
      printf("%s", buffer);
    }
  }

  close(sockfd);

  return 0;
}