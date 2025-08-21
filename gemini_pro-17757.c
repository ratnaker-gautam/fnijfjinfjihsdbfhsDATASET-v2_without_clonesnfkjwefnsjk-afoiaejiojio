//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

typedef struct {
  int code;
  char *msg;
} http_status;

http_status http_codes[] = {
  {200, "OK"},
  {404, "Not Found"},
  {500, "Internal Server Error"}
};

char *http_mime[] = {
  {".html", "text/html"},
  {".css", "text/css"},
  {".js", "application/javascript"},
  {".jpg", "image/jpeg"},
  {".png", "image/png"}
};

int get_status_msg(int code) {
  int i;
  for (i = 0; i < sizeof(http_codes) / sizeof(http_codes[0]); i++) {
    if (http_codes[i].code == code) {
      return http_codes[i].msg;
    }
  }
  return NULL;
}

char *get_mime_type(char *file) {
  int i;
  for (i = 0; i < sizeof(http_mime) / sizeof(http_mime[0]); i++) {
    if (strcmp(file, http_mime[i]) == 0) {
      return http_mime[i];
    }
  }
  return NULL;
}

void send_file(int sock, char *file) {
  FILE *fp;
  char *mime;
  char *buf;
  int len;

  fp = fopen(file, "rb");
  if (fp == NULL) {
    send_error(sock, 404);
    return;
  }

  fseek(fp, 0, SEEK_END);
  len = ftell(fp);
  rewind(fp);

  buf = malloc(len + 1);
  if (buf == NULL) {
    send_error(sock, 500);
    return;
  }

  fread(buf, 1, len, fp);

  mime = get_mime_type(file);
  if (mime == NULL) {
    mime = "text/plain";
  }

  fprintf(sock, "HTTP/1.1 %d %s\n", 200, get_status_msg(200));
  fprintf(sock, "Content-Type: %s\n", mime);
  fprintf(sock, "Content-Length: %d\n", len);
  fprintf(sock, "\n");

  fwrite(buf, 1, len, sock);
  free(buf);
  fclose(fp);
}

void send_error(int sock, int code) {
  fprintf(sock, "HTTP/1.1 %d %s\n", code, get_status_msg(code));
  fprintf(sock, "Content-Type: text/html\n");
  fprintf(sock, "\n");
  fprintf(sock, "<html><head><title>%d %s</title></head><body><h1>%d %s</h1></body></html>\n", code, get_status_msg(code), code, get_status_msg(code));
}

int main(int argc, char **argv) {
  int sockfd, newsockfd, portno;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buf[256];
  char *file;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <port>\n", argv[0]);
    exit(1);
  }

  portno = atoi(argv[1]);

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, 5);

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      continue;
    }

    memset(buf, 0, sizeof(buf));
    read(newsockfd, buf, sizeof(buf));

    file = strstr(buf, "GET ") + 4;
    file[strcspn(file, " ")] = 0;

    if (strcmp(file, "/") == 0) {
      file = "index.html";
    }

    send_file(newsockfd, file);
    close(newsockfd);
  }

  close(sockfd);
  return 0;
}