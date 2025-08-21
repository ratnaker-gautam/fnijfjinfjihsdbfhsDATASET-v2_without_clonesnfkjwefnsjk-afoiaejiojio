//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: accurate
/*
 * Drone Remote Control Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, conn;
  struct sockaddr_in serv_addr;
  struct sockaddr_in cli_addr;
  socklen_t cli_len = sizeof(cli_addr);
  char buffer[1024];

  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    printf("socket() failed\n");
    return -1;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("bind() failed\n");
    return -1;
  }

  if (listen(sock, 3) < 0) {
    printf("listen() failed\n");
    return -1;
  }

  while (1) {
    conn = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (conn < 0) {
      printf("accept() failed\n");
      return -1;
    }

    recv(conn, buffer, 1024, 0);
    printf("Received message from client: %s\n", buffer);

    send(conn, "Hello from server!", 1024, 0);

    close(conn);
  }

  close(sock);

  return 0;
}