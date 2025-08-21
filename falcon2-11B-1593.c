//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080

int main() {
  int sockfd, portno, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set up the address structs for this process and the server process
  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind to the port
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  // Start listening for incoming connections
  listen(sockfd, 3);
  clilen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    // Read the message from the client
    bzero(buffer, sizeof(buffer));
    recv(newsockfd, buffer, sizeof(buffer), 0);
    printf("Received message: %s\n", buffer);

    // Send a message back to the client
    send(newsockfd, "Hello, client!\n", strlen("Hello, client!\n"), 0);

    // Close the connection
    close(newsockfd);
  }

  return 0;
}