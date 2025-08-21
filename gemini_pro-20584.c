//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  int server_fd, new_socket, valread, client_addr_len;
  struct sockaddr_in server_addr, client_addr;

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    return -1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return -1;
  }

  if (listen(server_fd, 3) < 0) {
    perror("listen");
    return -1;
  }

  client_addr_len = sizeof(client_addr);
  while (1) {
    new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (new_socket < 0) {
      perror("accept");
      continue;
    }

    char buffer[1024];
    valread = read(new_socket, buffer, 1024);
    if (valread < 0) {
      perror("read");
      close(new_socket);
      continue;
    }

    char *cmd = "ps -ef | grep -v grep | grep ssh";
    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
      perror("popen");
      close(new_socket);
      continue;
    }

    char output[1024];
    while (fgets(output, 1024, fp) != NULL) {
      if (strstr(output, "root") != NULL) {
        char msg[] = "Possible SSH intrusion detected!";
        send(new_socket, msg, strlen(msg), 0);
        break;
      }
    }

    pclose(fp);
    close(new_socket);
  }

  close(server_fd);
  return 0;
}