//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

int main() {
  int sockfd, newsockfd, port = 50001;
  struct sockaddr_in srv_addr, cli_addr;
  char buf[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  srv_addr.sin_family = AF_INET;
  srv_addr.sin_port = htons(port);
  srv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr));

  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);

  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    int bytes_read = read(newsockfd, buf, 1024);

    if (bytes_read < 0) {
      perror("Error reading from socket");
      break;
    }

    printf("Received: %s\n", buf);

    int bytes_written = write(newsockfd, buf, bytes_read);

    if (bytes_written < 0) {
      perror("Error writing to socket");
      break;
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}