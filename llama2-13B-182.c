//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT_RANGE 1024  // range of ports to scan

int main(int argc, char *argv[]) {
  // check for valid input
  if (argc < 2) {
    printf("Usage: %s <target_ip_address>\n", argv[0]);
    return 1;
  }

  // parse target IP address
  struct in_addr target_ip;
  char *ip_str = argv[1];
  inet_pton(AF_INET, ip_str, &target_ip);

  // create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    return 1;
  }

  // set up address structure
  struct sockaddr_in target_addr;
  target_addr.sin_family = AF_INET;
  target_addr.sin_port = htons(0); // zero out port number
  target_addr.sin_addr = target_ip;

  // connect to target host
  if (connect(sock, (struct sockaddr *)&target_addr, sizeof(target_addr)) < 0) {
    perror("connect() failed");
    close(sock);
    return 1;
  }

  // loop through ports in range
  for (int i = 1; i <= PORT_RANGE; i++) {
    // create a packet with the target IP and port number
    struct sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(i);
    local_addr.sin_addr = target_ip;

    // send packet and receive response
    int packet_len = sendto(sock, "ABC", 3, 0, (struct sockaddr *)&local_addr, sizeof(local_addr));
    char buffer[1024];
    recvfrom(sock, buffer, 1024, 0, NULL, NULL);

    // check if packet was received with a valid response
    if (packet_len > 0 && buffer[0] == 'OK') {
      // port is open, print IP and port
      printf("%s:%d\n", inet_ntoa(target_ip), ntohs(local_addr.sin_port));
    }
  }

  // close socket
  close(sock);

  return 0;
}