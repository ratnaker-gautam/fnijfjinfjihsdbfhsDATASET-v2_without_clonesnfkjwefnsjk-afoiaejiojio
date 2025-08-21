//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[256];

  /* Create a socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  /* Specify the server address and port */
  portno = 143;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(portno);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  /* Connect to the server */
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    exit(1);
  }

  /* Say hello to the server */
  strcpy(buffer, "A01 CAPABILITY\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("ERROR sending CAPABILITY command");
    exit(1);
  }

  /* Receive the server's response */
  if (recv(sockfd, buffer, 256, 0) < 0) {
    perror("ERROR receiving CAPABILITY response");
    exit(1);
  }

  /* Parse the server's response */
  printf("Server capabilities:\n%s", buffer);

  /* Close the socket */
  close(sockfd);

  return 0;
}