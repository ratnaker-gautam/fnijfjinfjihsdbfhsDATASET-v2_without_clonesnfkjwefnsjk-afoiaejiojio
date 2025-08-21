//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 31337

int main() {
  int sockfd, newsockfd, clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0)
    perror("ERROR opening socket");
  bzero((char *)&serv_addr, sizeof(serv_addr));

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    perror("ERROR on binding");

  listen(sockfd, 5);
  clilen = sizeof(cli_addr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
      perror("ERROR on accept");

    int bytes_received = read(newsockfd, buffer, sizeof(buffer));
    if (bytes_received < 0)
      perror("ERROR reading from socket");

    char *command = strtok(buffer, " ");
    char *args = strtok(NULL, "");

    if (!strcmp(command, "radiation_level")) {
      int level = rand() % 1000;
      printf("Radiation level is %d Sieverts.\n", level);
      char response[256];
      snprintf(response, sizeof(response), "%d", level);
      write(newsockfd, response, sizeof(response));
    } else if (!strcmp(command, "scavenge")) {
      char *items[] = {"water", "food", "ammo", "meds", "tools"};
      char item[256];
      strcpy(item, items[rand() % 5]);
      printf("Found %s.\n", item);
      write(newsockfd, item, sizeof(item));
    } else if (!strcmp(command, "repair")) {
      int success = rand() % 2;
      if (success) {
        printf("Repairs successful.\n");
        write(newsockfd, "success", sizeof("success"));
      } else {
        printf("Repairs failed.\n");
        write(newsockfd, "failure", sizeof("failure"));
      }
    } else if (!strcmp(command, "quit")) {
      printf("Connection closed.\n");
      close(newsockfd);
    } else {
      printf("Invalid command.\n");
      write(newsockfd, "invalid", sizeof("invalid"));
    }
  }

  close(sockfd);
  return 0;
}