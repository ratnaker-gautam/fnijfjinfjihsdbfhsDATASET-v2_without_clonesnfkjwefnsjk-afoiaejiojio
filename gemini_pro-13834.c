//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[MAX_BUF_SIZE];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    return 1;
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));

  portno = PORT;

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *) &serv_addr,
          sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    return 1;
  }

  listen(sockfd,5);

  while(1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      continue;
    }

    int n;
    bzero(buffer,MAX_BUF_SIZE);
    n = read(newsockfd,buffer,MAX_BUF_SIZE-1);
    if (n < 0) {
      perror("ERROR reading from socket");
      continue;
    }

    printf("Here is the message: %s\n",buffer);

    n = write(newsockfd,"HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><head></head><body><h1>Hello World!</h1><p>This is a response from the server.</p></body></html>\n",strlen("HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><head></head><body><h1>Hello World!</h1><p>This is a response from the server.</p></body></html>\n"));
    if (n < 0) {
      perror("ERROR writing to socket");
      continue;
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0; 
}