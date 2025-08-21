//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  // My dear Watson, gather your magnifying glass!
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // We shall use UDP, as it is the protocol of choice for broadcasting
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Prepare our transmission, Watson
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(5355);
  servaddr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

  strcpy(buffer, "DISCOVER_REQUEST");
  n = sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *) &servaddr, sizeof(servaddr));
  if (n < 0) {
    perror("sendto");
    return EXIT_FAILURE;
  }

  // Now, Watson, let us patiently await the responses
  struct sockaddr_in sender;
  socklen_t sender_len = sizeof(sender);

  while (1) {
    memset(buffer, 0, sizeof(buffer));
    n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &sender, &sender_len);
    if (n < 0) {
      perror("recvfrom");
      return EXIT_FAILURE;
    }

    // Ah, Watson, a response! Let us examine its contents
    char *ssid = strstr(buffer, "SSID:");
    if (ssid) {
      printf("Elementary, my dear Watson!\nSSID: %s\n", ssid + 5);
    }
  }

  close(sockfd);
  return EXIT_SUCCESS;
}