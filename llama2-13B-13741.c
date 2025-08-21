//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Please specify a target IP address\n");
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port 80
  inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

  // loop through the port range
  for (int i = 1; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr;
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

    // connect to the target port
    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("connect failed");
      continue;
    }

    // send a SYN packet to the target port
    int syn_packet = (i == 1) ? 0x13 : 0x14; // 0x13 for SYN, 0x14 for ACK
    send(sock, &syn_packet, sizeof(syn_packet), 0);

    // wait for a response (if any)
    char buffer[1024];
    ssize_t recv_size = recv(sock, buffer, 1024, 0);
    if (recv_size < 0) {
      perror("recv failed");
      continue;
    }

    // print the response (if any)
    printf("Received response from %s: %s\n", inet_ntoa(client_addr.sin_addr), buffer);
  }

  close(sock);
  return 0;
}