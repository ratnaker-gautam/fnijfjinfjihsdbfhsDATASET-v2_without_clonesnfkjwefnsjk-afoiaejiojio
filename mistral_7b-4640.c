//MISTRAL-7B DATASET v1.0 Category: Wireless Network Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define SSID_LEN 32
#define BUF_SIZE 1024

int main(void) {
  int sockfd, i, j, len;
  char buf[BUF_SIZE];
  char ssid[SSID_LEN];
  struct sockaddr_in serv_addr;
  struct hostent *server;

  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket: ");
    exit(1);
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(5000);

  for (i = 0; i <= 150; i++) { // Change this to scan all possible SSIDs
    snprintf(ssid, sizeof(ssid), "%s%d", "SSID", i);

    if (inet_pton(AF_INET, "192.168.1.1", &serv_addr.sin_addr) <= 0) {
      fprintf(stderr, "Invalid address/ Address not supported\n");
      exit(1);
    }

    len = sendto(sockfd, ssid, strlen(ssid), 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (len < 0) {
      perror("sendto: ");
      exit(1);
    }

    memset(buf, 0, BUF_SIZE);
    len = recvfrom(sockfd, buf, BUF_SIZE, 0, NULL, NULL);
    if (len < 0) {
      perror("recvfrom: ");
      exit(1);
    }

    for (j = 0; j < len; j++) {
      if (strstr(buf + j, "SSID:") && strstr(buf + j, ssid)) {
        printf("Found network: %s\n", ssid);
        break;
      }
    }
  }

  close(sockfd);
  return 0;
}