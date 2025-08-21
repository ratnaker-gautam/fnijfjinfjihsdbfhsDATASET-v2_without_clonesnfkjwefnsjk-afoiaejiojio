//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  int sockfd, portno, clilen;
  struct sockaddr_in server, client;
  char buffer[1024];

  /* Create socket */
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  /* Assign server's address */
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);

  /* Bind socket to server's address */
  if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  /* Listen for incoming connections */
  listen(sockfd, 5);

  while (1) {
    clilen = sizeof(client);
    sockfd = accept(sockfd, (struct sockaddr *)&client, &clilen);
    if (sockfd < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Connected by %s\n", inet_ntoa(client.sin_addr));

    /* Read message from client */
    recv(sockfd, buffer, 1024, 0);

    /* Print message to console */
    printf("%s\n", buffer);

    /* Send message back to client */
    send(sockfd, buffer, strlen(buffer), 0);

    /* Close connection */
    close(sockfd);
  }

  close(sockfd);
  return 0;
}