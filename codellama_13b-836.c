//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110
#define POP3_TIMEOUT 10

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <server_address>\n", argv[0]);
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  char buf[1024];
  int n = read(sock, buf, sizeof(buf));
  if (n < 0) {
    perror("read");
    return 1;
  }

  printf("+OK POP3 server ready.\n");

  while (1) {
    char *cmd = fgets(buf, sizeof(buf), stdin);
    if (cmd == NULL) {
      break;
    }

    send(sock, cmd, strlen(cmd), 0);

    n = read(sock, buf, sizeof(buf));
    if (n < 0) {
      perror("read");
      return 1;
    }

    printf("%s\n", buf);
  }

  close(sock);
  return 0;
}