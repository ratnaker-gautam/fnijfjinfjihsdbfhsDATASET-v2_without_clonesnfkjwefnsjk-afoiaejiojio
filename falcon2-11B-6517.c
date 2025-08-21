//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

struct pop3_client_t {
  char ip[16];
  int port;
  int timeout;
};

int main(int argc, char* argv[]) {
  struct pop3_client_t client;

  client.ip[0] = '1';
  client.ip[1] = '2';
  client.ip[2] = '3';
  client.ip[3] = '4';
  client.ip[4] = '5';
  client.ip[5] = '6';
  client.ip[6] = '7';
  client.ip[7] = '8';
  client.ip[8] = '9';
  client.ip[9] = '0';
  client.ip[10] = '0';
  client.ip[11] = '0';
  client.ip[12] = '0';
  client.ip[13] = '0';
  client.ip[14] = '0';
  client.ip[15] = '0';

  client.port = 110;
  client.timeout = 60;

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_address;

  bzero(&server_address, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(client.port);
  bcopy(client.ip, server_address.sin_addr.s_addr, sizeof(server_address.sin_addr));

  if (connect(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  char response[256];
  snprintf(response, sizeof(response), "USER %s\r\n", "your_username");

  send(sockfd, response, strlen(response), 0);
  printf("%s\n", response);

  snprintf(response, sizeof(response), "PASS %s\r\n", "your_password");

  send(sockfd, response, strlen(response), 0);
  printf("%s\n", response);

  if (strcmp(response, "OK") == 0) {
    char email[256];
    int num_emails;

    snprintf(response, sizeof(response), "STAT\r\n");

    send(sockfd, response, strlen(response), 0);
    printf("%s\n", response);

    num_emails = atoi(response);

    for (int i = 0; i < num_emails; i++) {
      snprintf(response, sizeof(response), "RETR %d\r\n", i + 1);

      send(sockfd, response, strlen(response), 0);
      printf("%s\n", response);

      bzero(email, sizeof(email));

      recv(sockfd, email, sizeof(email), 0);
      printf("%s\n", email);
    }

    printf("All emails have been downloaded.\n");
  }

  close(sockfd);
  exit(EXIT_SUCCESS);
}