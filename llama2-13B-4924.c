//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void port_scanner(int s, struct sockaddr_in *addr) {
  char *ports[PORT_RANGE];
  int i, j, found = 0;

  for (i = 0; i < PORT_RANGE; i++) {
    ports[i] = (char *)malloc(3 * sizeof(char));
    sprintf(ports[i], "%d", i + 1);
  }

  for (i = 0; i < PORT_RANGE; i++) {
    if (connect(s, (struct sockaddr *)addr, sizeof(struct sockaddr_in)) == 0) {
      found = 1;
      break;
    }
  }

  if (found) {
    for (j = 0; j < PORT_RANGE; j++) {
      if (bind(s, (struct sockaddr *)addr, sizeof(struct sockaddr_in)) == 0) {
        printf("Port %d is open\n", j + 1);
      }
    }
  } else {
    for (j = 0; j < PORT_RANGE; j++) {
      if (listen(s, 3) == 0) {
        printf("Port %d is closed\n", j + 1);
      }
    }
  }

  for (i = 0; i < PORT_RANGE; i++) {
    free(ports[i]);
  }
}

int main() {
  int s, client_addr_size;
  struct sockaddr_in client_addr, server_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  if ((s = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket creation failed");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  if (bind(s, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(s, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  while (1) {
    client_addr_size = sizeof(client_addr);
    if ((accept(s, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
      perror("accept failed");
      continue;
    }

    port_scanner(s, &client_addr);

    close(s);
  }

  return 0;
}