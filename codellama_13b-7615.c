//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFLEN 512

int main(int argc, char *argv[]) {
  int sock, new_sock, clilen;
  char buffer[BUFLEN];
  struct sockaddr_in serv_addr, cli_addr;

  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket");
    exit(1);
  }

  memset((char *) &serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Bind");
    exit(1);
  }

  if (listen(sock, 5) < 0) {
    perror("Listen");
    exit(1);
  }

  clilen = sizeof(cli_addr);

  while (1) {
    if ((new_sock = accept(sock, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
      perror("Accept");
      exit(1);
    }

    memset(buffer, 0, BUFLEN);

    if (read(new_sock, buffer, BUFLEN) < 0) {
      perror("Read");
      exit(1);
    }

    printf("Received: %s\n", buffer);

    if (strstr(buffer, "USER")) {
      printf("Possible intrusion detected\n");
      close(new_sock);
    } else {
      printf("No intrusion detected\n");
      close(new_sock);
    }
  }

  return 0;
}