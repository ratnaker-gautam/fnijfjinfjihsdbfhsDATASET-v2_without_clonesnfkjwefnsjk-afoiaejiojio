//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

static char *grabhost(char *path)
{
  char *h = strdup(path);
  char *p;
  if (h == NULL) perror("strdup"), exit(1);
  for (p = h; *p && *p != '/'; p++)
    ;
  *p = '\0';
  return h;
}

static char *grabpath(char *path)
{
  char *p = strdup(path);
  if (p == NULL) perror("strdup"), exit(1);
  while (*p && *p == '/') p++;
  return p;
}

static char *httpget(char *host, char *path)
{
  struct sockaddr_in addr;
  int sock, n, on = 1;
  char *buf = NULL;
  size_t size = 0;

  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    goto end;
  }

  if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
    perror("setsockopt");
    goto end;
  }

  addr.sin_family = AF_INET;
  addr.sin_port = htons(80);
  if (inet_aton(host, &addr.sin_addr) == 0) {
    perror("inet_aton");
    goto end;
  }

  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("connect");
    goto end;
  }

  char req[512];
  snprintf(req, sizeof(req),
      "GET %s HTTP/1.0\r\n"
      "Host: %s\r\n"
      "\r\n",
      path, host);

  if (write(sock, req, strlen(req)) < 0) {
    perror("write");
    goto end;
  }

  while ((n = read(sock, buf, 512)) > 0) {
    if (buf == NULL) {
      buf = malloc(n);
      if (buf == NULL) perror("malloc"), size = 0;
    }
    if (buf != NULL) {
      char *ptr = realloc(buf, size + n);
      if (ptr == NULL) perror("realloc"), size = 0;
      buf = ptr;
      memcpy(buf + size, n, buf);
      size += n;
    }
  }

end:
  if (sock >= 0) close(sock);
  return buf;
}

int main(void)
{
  int n;
  char buf[1024];
  char *path, *host, *end;

  while ((n = read(0, buf, sizeof(buf) - 1)) > 0) {
    if (n < 0) {
      perror("read");
      exit(1);
    }
    buf[n] = '\0';
    if (strstr(buf, "GET ") == buf) {
      path = grabpath(buf);
      host = grabhost(buf);
      end = strstr(buf, "\r\n");
      if (end != NULL) end[0] = '\0';
      printf("HTTP/1.0 200 OK\r\n"
          "Content-Type: text/plain\r\n\r\n");
      printf("%s\n", httpget(host, path));
      free(host);
      free(path);
    }
    else
      printf("HTTP/1.0 400 Bad Request\r\n\r\n");
  }
  return 0;
}