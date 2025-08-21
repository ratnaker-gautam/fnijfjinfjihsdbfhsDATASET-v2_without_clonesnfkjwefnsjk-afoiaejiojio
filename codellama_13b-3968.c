//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 143
#define MAX_MSG_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, ret;
  struct sockaddr_in server_addr;
  char *server_ip = "imap.gmail.com";
  char msg[MAX_MSG_SIZE];

  // create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

  // connect to server
  ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (ret == -1) {
    perror("connect");
    exit(1);
  }

  // send a message to the server
  strcpy(msg, "HELO");
  send(sock, msg, strlen(msg), 0);

  // receive a message from the server
  ret = recv(sock, msg, MAX_MSG_SIZE, 0);
  if (ret == -1) {
    perror("recv");
    exit(1);
  }
  printf("Received message: %s\n", msg);

  // close the socket
  close(sock);

  return 0;
}