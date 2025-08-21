//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_Clients 10
#define PORT 8080

typedef struct Client {
  int sockfd;
  char name[256];
} Client;

Client clients[MAX_Clients];

void handleClient(int sockfd) {
  Client* client = NULL;
  for (int i = 0; i < MAX_Clients; i++) {
    if (clients[i].sockfd == sockfd) {
      client = &clients[i];
      break;
    }
  }

  if (client) {
    char message[256];
    printf("Client: %s, Message: ", client->name);
    read(sockfd, message, 256);
    printf("%s\n", message);
  } else {
    printf("Error: Client not found.\n");
  }
}

int main() {
  int listenfd, sockfd, i, client_count = 0;
  struct sockaddr_in server_addr, client_addr;

  listenfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    sockfd = accept(listenfd, (struct sockaddr *)&client_addr, NULL);
    if (sockfd != -1) {
      clients[client_count].sockfd = sockfd;
      clients[client_count].name[0] = '\0';
      client_count++;

      handleClient(sockfd);
    }
  }

  return 0;
}