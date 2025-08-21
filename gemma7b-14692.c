//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  //Ephemeral Socket
  int sockfd = socket(AF_INET, SOCK_STREAM, htons(25));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  //Bind Socket to Port
  struct sockaddr_in srv_addr;
  srv_addr.sin_family = AF_INET;
  srv_addr.sin_port = htons(25);
  if (bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  //Listen for Client Connection
  int client_sockfd;
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (client_sockfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  //Send and Receive Email
  char buffer[MAX_BUFFER_SIZE];
  memset(buffer, 0, MAX_BUFFER_SIZE);

  //Get email subject and message from client
  recv(client_sockfd, buffer, MAX_BUFFER_SIZE, 0);
  printf("Subject: %s\n", buffer);

  //Get email message from client
  recv(client_sockfd, buffer, MAX_BUFFER_SIZE, 0);
  printf("Message: %s\n", buffer);

  //Send email confirmation to client
  snprintf(buffer, MAX_BUFFER_SIZE, "Email received: %s", buffer);
  send(client_sockfd, buffer, strlen(buffer), 0);

  //Close Client Socket
  close(client_sockfd);

  //Close Server Socket
  close(sockfd);

  return 0;
}