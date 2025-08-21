//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_CHECKS 5

typedef struct Check {
  char *name;
  int port;
  int socket_fd;
  int last_status;
} Check;

Check checks[MAX_CHECKS] = {
  {"Web Server", 80, -1, 0},
  {"Database", 3306, -1, 0},
  {"Application", 8080, -1, 0}
};

int main() {
  int i, sockfd, status;
  char buf[1024];

  // Connect to each check's socket
  for (i = 0; i < MAX_CHECKS; i++) {
    checks[i].socket_fd = socket(AF_INET, SOCK_STREAM, htons(checks[i].port));
    connect(checks[i].socket_fd, (struct sockaddr *)&checks[i].name, sizeof(checks[i].name));
  }

  // Send a command to each check
  for (i = 0; i < MAX_CHECKS; i++) {
    sprintf(buf, "Ping");
    write(checks[i].socket_fd, buf, strlen(buf));
  }

  // Receive the check's status
  for (i = 0; i < MAX_CHECKS; i++) {
    read(checks[i].socket_fd, buf, 1024);
    checks[i].last_status = atoi(buf);
  }

  // Print the results
  for (i = 0; i < MAX_CHECKS; i++) {
    printf("%s is %s\n", checks[i].name, checks[i].last_status == 0 ? "online" : "offline");
  }

  return 0;
}