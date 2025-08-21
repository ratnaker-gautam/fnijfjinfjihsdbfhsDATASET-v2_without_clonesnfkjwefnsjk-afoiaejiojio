//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <assert.h>

#define BRAVE_PORT_SCANNER_VERSION "1.0.0-beta-1"

int main(void) {
  printf("BRAVE PORT SCANNER v%s\n", BRAVE_PORT_SCANNER_VERSION);

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(80),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    return 1;
  }

  char *host_name = "google.com";
  int port_range = 1024;

  printf("Scanning ports %d to %d on %s...\n",
      port_range, port_range, host_name);

  for (int port = port_range; port > 0; --port) {
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(port),
      .sin_addr.s_addr = inet_addr(host_name)
    };

    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect() failed");
      continue;
    }

    char buffer[1024];
    int bytes_read = recv(sock, buffer, 1024, 0);
    if (bytes_read < 0) {
      perror("recv() failed");
      close(sock);
      continue;
    }

    printf("Port %d on %s is open and responding with %s\n",
        port, host_name, buffer);

    close(sock);
  }

  close(sock);

  return 0;
}