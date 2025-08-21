//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>

#define MAX_BUFFER_SIZE 4096

typedef struct ProxyClient {
  int clientSocketFd;
  char clientIp[16];
  int clientPort;
} ProxyClient;

ProxyClient clients[1024] = {0};

int nextClientIndex = 0;

void handleClient(int clientSocketFd) {
  ProxyClient *client = &clients[nextClientIndex++];

  client->clientSocketFd = clientSocketFd;
  client->clientIp[0] = '\0';
  client->clientPort = 0;

  char buffer[MAX_BUFFER_SIZE];
  int readBytes = read(clientSocketFd, buffer, MAX_BUFFER_SIZE);

  if (readBytes > 0) {
    printf("Client: %s:%d> %s\n", client->clientIp, client->clientPort, buffer);
  }

  close(clientSocketFd);
}

int main() {
  int listenSocketFd = socket(AF_INET, SOCK_STREAM, htons(8080));

  if (listenSocketFd == -1) {
    perror("Error creating listen socket");
    exit(1);
  }

  printf("Proxy server listening on port 8080...\n");

  while (1) {
    int clientSocketFd = accept(listenSocketFd, NULL, NULL);

    if (clientSocketFd != -1) {
      handleClient(clientSocketFd);
    }
  }

  return 0;
}