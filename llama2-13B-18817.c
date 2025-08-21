//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {

  if (argc < 2) {
    printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(1024); // random port
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // scan ports
  for (int i = 0; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

    socklen_t client_len = sizeof(client_addr);
    getpeername(sock, (struct sockaddr *)&client_addr, &client_len);

    if (client_len > 0) {
      printf("Port %d is open on %s\n", ntohs(client_addr.sin_port),
             inet_ntoa(client_addr.sin_addr));
    }
  }

  close(sock);

  return 0;
}