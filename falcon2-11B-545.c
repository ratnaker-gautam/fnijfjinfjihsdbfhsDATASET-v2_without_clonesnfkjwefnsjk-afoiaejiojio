//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {

  /* Allocate memory for buffer */
  char buffer[1024];

  /* Initialize variables */
  int sockfd, n, len, portno, addrlen;
  struct sockaddr_in serv_addr;

  /* Create a TCP/IP socket */
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  /* Set up the server address struct */
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(9090);

  /* Bind the socket to the port */
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  /* Listen for incoming connections */
  listen(sockfd, 5);

  portno = 9090;
  addrlen = sizeof(serv_addr);

  printf("Waiting for connections\n");
  while(1) {
    printf("Waiting for connections...\n");
    n = accept(sockfd,(struct sockaddr*)NULL,NULL);
    if (n < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }
    else {
      printf("Connection established with client\n");
      printf("Sending data to client\n");
      send(n,"Hello from server\n",15,0);
      printf("Data sent successfully\n");
      printf("Closing connection with client\n");
      close(n);
      printf("Connection closed\n");
    }
  }

  return 0;
}