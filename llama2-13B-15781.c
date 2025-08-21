//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan (1024-65535)
#define MAX_HOSTNAME_LEN 100 // max length of hostname

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <host_ip>\n", argv[0]);
    return 1;
  }

  char *host_ip = argv[1];
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 2;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(0); // listen on all available ports
  inet_pton(AF_INET, host_ip, &server_addr.sin_addr);

  int result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (result < 0) {
    perror("connect() failed");
    close(sock);
    return 3;
  }

  char buffer[256];
  int i = 0;
  while (i < PORT_RANGE) {
    // send a SYN packet to the server
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(i);
    inet_pton(AF_INET, host_ip, &client_addr.sin_addr);

    socklen_t client_len = sizeof(client_addr);
    result = getpeername(sock, (struct sockaddr *)&client_addr, &client_len);
    if (result < 0) {
      perror("getpeername() failed");
      break;
    }

    // send a ACK packet to the server
    result = sendto(sock, buffer, 1, 0, (struct sockaddr *)&client_addr, client_len);
    if (result < 0) {
      perror("sendto() failed");
      break;
    }

    // receive the response from the server
    result = recvfrom(sock, buffer, 256, 0, (struct sockaddr *)&client_addr, &client_len);
    if (result < 0) {
      perror("recvfrom() failed");
      break;
    }

    // print the response from the server
    printf("%d is open\n", ntohs(client_addr.sin_port));

    i++;
  }

  close(sock);
  return 0;
}