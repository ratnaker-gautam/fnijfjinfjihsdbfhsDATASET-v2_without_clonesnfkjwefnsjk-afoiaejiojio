//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>

int main(int argc, char* argv[]) {
  int sock, newsock, portno, clilen, ret;
  char buffer[1025];
  struct sockaddr_in serv_addr, cli_addr;
  struct hostent *server;

  sock = socket(AF_INET, SOCK_STREAM, 0);

  if (sock < 0) {
    printf("Error opening socket\n");
    exit(0);
  }

  memset(&serv_addr, '0', sizeof(serv_addr));

  portno = atoi("8080");

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("Error binding socket\n");
    exit(0);
  }

  listen(sock, 5);

  while (1) {
    clilen = sizeof(cli_addr);
    newsock = accept(sock, (struct sockaddr*)&cli_addr, &clilen);

    if (newsock < 0) {
      printf("Error accepting connection\n");
      exit(0);
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    ret = send(newsock, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"), 0);

    if (ret < 0) {
      printf("Error sending response\n");
      exit(0);
    }

    close(newsock);
  }

  return 0;
}