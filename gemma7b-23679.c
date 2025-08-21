//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_HOSTS 1000

int main() {
  int i, hosts_count = 0, status;
  char host_list[MAX_HOSTS][256];

  // Get the host list from the user
  printf("Enter a list of hosts, separated by commas: ");
  fgets(host_list[0], 256, stdin);

  // Split the host list into individual hosts
  char *host_ptr = strtok(host_list[0], ",");
  while (host_ptr) {
    strcpy(host_list[hosts_count++], host_ptr);
    host_ptr = strtok(NULL, ",");
  }

  // Ping each host
  for (i = 0; i < hosts_count; i++) {
    status = ping(host_list[i]);
    if (status == 0) {
      printf("%s is alive.\n", host_list[i]);
    } else {
      printf("%s is not alive.\n", host_list[i]);
    }
  }

  return 0;
}

int ping(char *host) {
  int sockfd, ping_status;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
  if (sockfd < 0) {
    return -1;
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(53);
  servaddr.sin_addr.s_addr = inet_addr(host);

  // Send a ping message
  sendto(sockfd, "ping", 4, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

  // Listen for a response
  recvfrom(sockfd, &ping_status, 1, 0, (struct sockaddr *)&servaddr, NULL);

  // Close the socket
  close(sockfd);

  // Return the ping status
  return ping_status;
}