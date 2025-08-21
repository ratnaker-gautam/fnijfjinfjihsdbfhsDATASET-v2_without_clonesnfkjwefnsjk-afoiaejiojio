//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main() {
  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Get the local IP address.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(0);

  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Get the local port number.
  socklen_t len = sizeof(addr);
  if (getsockname(sock, (struct sockaddr *)&addr, &len) == -1) {
    perror("getsockname");
    exit(EXIT_FAILURE);
  }

  // Create a QoS structure.
  struct qos_data {
    int rcvtime;
    int sendtime;
    int delay;
  } qos;

  // Set the QoS options.
  int rc = setsockopt(sock, IPPROTO_IP, IP_TOS, &qos, sizeof(qos));
  if (rc == -1) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Get the QoS options.
  len = sizeof(qos);
  rc = getsockopt(sock, IPPROTO_IP, IP_TOS, &qos, &len);
  if (rc == -1) {
    perror("getsockopt");
    exit(EXIT_FAILURE);
  }

  // Print the QoS options.
  printf("Receive time: %d\n", qos.rcvtime);
  printf("Send time: %d\n", qos.sendtime);
  printf("Delay: %d\n", qos.delay);

  // Close the socket.
  close(sock);

  return 0;
}