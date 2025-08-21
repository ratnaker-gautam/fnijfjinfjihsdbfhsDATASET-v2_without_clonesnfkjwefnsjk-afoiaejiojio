//Gemma-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Donald Knuth
#include <stdio.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  socklen_t client_len;
  char buffer[BUFFER_SIZE];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  client_len = sizeof(client_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return 1;
  }

  printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

  while (1) {
    int bytes_read = read(newsockfd, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Error reading from socket");
      break;
    }

    int bytes_written = write(newsockfd, buffer, bytes_read);
    if (bytes_written < 0) {
      perror("Error writing to socket");
      break;
    }

    if (strcmp(buffer, "quit") == 0) {
      break;
    }

    printf("Client: %s\n", buffer);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}