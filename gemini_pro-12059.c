//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <signal.h>

#define MAX_HOSTS 100
#define MAX_PORTS 100
#define MAX_HOP_COUNT 100

typedef struct {
  char hostname[100];
  int port;
} host_t;

typedef struct {
  host_t host;
  int hop_count;
} hop_t;

int main() {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char buffer[1024];
  host_t hosts[MAX_HOSTS];
  int num_hosts = 0;
  hop_t hops[MAX_HOP_COUNT];
  int num_hops = 0;

  // Initialize the socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
    exit(1);
  }

  // Set the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send the initial request to the server
  strcpy(buffer, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending request to server");
    exit(1);
  }

  // Receive the response from the server
  memset(buffer, 0, sizeof(buffer));
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("Error receiving response from server");
    exit(1);
  }

  // Parse the response from the server
  char *token;
  token = strtok(buffer, "\n");
  while (token != NULL) {
    if (strncmp(token, "Server: nginx", 13) == 0) {
      // Extract the hostname from the Server header
      char *hostname = strtok(token, " ");
      hostname = strtok(NULL, " ");
      strcpy(hosts[num_hosts].hostname, hostname);
      num_hosts++;
    } else if (strncmp(token, "Via: 1.1 ", 8) == 0) {
      // Extract the hostname and port from the Via header
      char *hostname = strtok(token, " ");
      hostname = strtok(NULL, " ");
      strcpy(hosts[num_hosts].hostname, hostname);
      num_hosts++;

      char *port = strtok(NULL, " ");
      port = strtok(NULL, " ");
      hosts[num_hosts].port = atoi(port);
      num_hosts++;
    }

    token = strtok(NULL, "\n");
  }

  // Close the socket
  close(sockfd);

  // Print the hosts and ports that were found
  printf("Hosts:\n");
  for (int i = 0; i < num_hosts; i++) {
    printf("%s:%d\n", hosts[i].hostname, hosts[i].port);
  }

  return 0;
}