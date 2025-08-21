//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CONNECTIONS 10

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  portno = 5000;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, MAX_CONNECTIONS);

  clilen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    bzero(buffer, 256);
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    printf("Client: %s\n", buffer);

    // Intrusion Detection System Logic
    char *suspicious_keywords[] = {"attack", "hack", "virus", "malware"};
    int num_keywords = sizeof(suspicious_keywords) / sizeof(char *);

    int found_suspicious_keyword = 0;
    for (int i = 0; i < num_keywords; i++) {
      if (strstr(buffer, suspicious_keywords[i]) != NULL) {
        found_suspicious_keyword = 1;
        break;
      }
    }

    if (found_suspicious_keyword) {
      printf("Suspicious activity detected from client: %s\n", buffer);
    } else {
      printf("No suspicious activity detected\n");
    }

    bzero(buffer, 256);
    n = write(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}