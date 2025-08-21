//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_HOSTS 1000

int main() {
  int sockfd, port, nhosts, i, status;
  struct sockaddr_in srvr_addr, client_addr;
  char host[MAX_HOSTS][256];

  nhosts = 0;
  FILE *fp = fopen("hosts.txt", "r");
  if (fp) {
    char line[256];
    while (fgets(line, 256, fp) != NULL) {
      strcpy(host[nhosts], line);
      nhosts++;
    }
    fclose(fp);
  }

  sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
  srvr_addr.sin_port = htons(port);
  srvr_addr.sin_family = AF_INET;
  srvr_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  for (i = 0; i < nhosts; i++) {
    client_addr.sin_port = htons(port);
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = inet_addr(host[i]);

    status = sendto(sockfd, "PING", 5, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    if (status < 0) {
      perror("Error sending ping");
    }

    char reply[256];
    status = recvfrom(sockfd, reply, 256, 0, (struct sockaddr *)&client_addr, NULL);
    if (status < 0) {
      perror("Error receiving reply");
    }

    printf("Host: %s, Reply: %s\n", host[i], reply);
  }

  close(sockfd);

  return 0;
}