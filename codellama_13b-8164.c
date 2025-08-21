//Code Llama-13B DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <errno.h>

  int main() {
      int sockfd, newsockfd, portno, clilen, n;
      char buffer[256];
      struct sockaddr_in serv_addr, cli_addr;
      int i;

      sockfd = socket(AF_INET, SOCK_STREAM, 0);
      if (sockfd < 0) {
          perror("Error opening socket");
          exit(1);
      }

      portno = 1234;
      serv_addr.sin_family = AF_INET;
      serv_addr.sin_port = htons(portno);
      serv_addr.sin_addr.s_addr = INADDR_ANY;
      bzero(&(serv_addr.sin_zero), 8);

      if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
          perror("Error binding socket");
          exit(1);
      }

      listen(sockfd, 5);
      clilen = sizeof(cli_addr);

      while (1) {
          newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
          if (newsockfd < 0) {
              perror("Error accepting socket");
              exit(1);
          }

          printf("Client connected with IP address %s and port number %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

          n = read(newsockfd, buffer, 255);
          if (n < 0) {
              perror("Error reading from socket");
              exit(1);
          }

          printf("Message received from client: %s\n", buffer);

          n = write(newsockfd, buffer, n);
          if (n < 0) {
              perror("Error writing to socket");
              exit(1);
          }

          close(newsockfd);
      }

      return 0;
  }