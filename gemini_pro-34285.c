//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: genius
#define _POSIX_C_SOURCE 199309L
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct packet {
  char *request;
  char *status;
  char *json;
};

static char *response_200 = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\n";
static char *response_404 = "HTTP/1.1 404 Not Found\nContent-Type: text/plain\n\n";

static void write_response(int fd, struct packet *p) {
  if (p->status) {
    write(fd, p->status, strlen(p->status));
  }
  write(fd, response_200, strlen(response_200));
  if (p->json) {
    write(fd, p->json, strlen(p->json));
  }
}

static void handle_request(int fd) {
  char buf[1024] = {0};
  struct packet p = {0};

  read(fd, buf, sizeof(buf));
  p.request = strstr(buf, "GET /");
  if (p.request) {
    p.json = "{\"message\": \"Hello, world!\"}";
    write_response(fd, &p);
    close(fd);
    return;
  }

  write_response(fd, &p);
  close(fd);
}

int main() {
  struct sockaddr_in addr;

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;
  bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));

  listen(sockfd, 5);
  for (;;) {
    int fd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (fd < 0) {
      perror("accept");
      continue;
    }
    handle_request(fd);
  }

  close(sockfd);
  return 0;
}