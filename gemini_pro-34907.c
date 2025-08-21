//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/time.h>

#define MAX_URLS 100
#define MAX_URL_LEN 1024
#define DEFAULT_INTERVAL 600
#define DEFAULT_TIMEOUT 30

typedef struct {
  char url[MAX_URL_LEN];
  int interval;
  int timeout;
  int status;
  struct timeval last_checked;
} url_monitor;

url_monitor urls[MAX_URLS];
int num_urls = 0;

int main(int argc, char **argv) {
  int i, j, opt;
  char *filename = NULL;
  int interval = DEFAULT_INTERVAL;
  int timeout = DEFAULT_TIMEOUT;

  while ((opt = getopt(argc, argv, "f:i:t:")) != -1) {
    switch (opt) {
      case 'f':
        filename = optarg;
        break;
      case 'i':
        interval = atoi(optarg);
        break;
      case 't':
        timeout = atoi(optarg);
        break;
      default:
        fprintf(stderr, "Usage: %s [-f filename] [-i interval] [-t timeout]\n", argv[0]);
        return 1;
    }
  }

  if (filename == NULL) {
    fprintf(stderr, "Error: no filename specified\n");
    return 1;
  }

  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", filename);
    return 1;
  }

  while (fgets(urls[num_urls].url, MAX_URL_LEN, fp) != NULL) {
    urls[num_urls].url[strlen(urls[num_urls].url) - 1] = '\0';
    urls[num_urls].interval = interval;
    urls[num_urls].timeout = timeout;
    urls[num_urls].status = 0;
    gettimeofday(&urls[num_urls].last_checked, NULL);
    num_urls++;
  }

  fclose(fp);

  while (1) {
    for (i = 0; i < num_urls; i++) {
      struct timeval now;
      gettimeofday(&now, NULL);

      if (now.tv_sec - urls[i].last_checked.tv_sec >= urls[i].interval) {
        struct addrinfo hints, *res;
        int sockfd;

        memset(&hints, 0, sizeof(hints));
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        char *host, *port;
        if (sscanf(urls[i].url, "http://%[^:]:%s", &host, &port) == 2) {
          if (getaddrinfo(host, port, &hints, &res) == 0) {
            sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
            if (sockfd != -1) {
              if (connect(sockfd, res->ai_addr, res->ai_addrlen) == 0) {
                urls[i].status = 1;
              } else {
                urls[i].status = 0;
              }
              close(sockfd);
            } else {
              urls[i].status = 0;
            }
          } else {
            urls[i].status = 0;
          }
        } else if (sscanf(urls[i].url, "https://%[^:]:%s", &host, &port) == 2) {
          if (getaddrinfo(host, port, &hints, &res) == 0) {
            sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
            if (sockfd != -1) {
              if (connect(sockfd, res->ai_addr, res->ai_addrlen) == 0) {
                urls[i].status = 1;
              } else {
                urls[i].status = 0;
              }
              close(sockfd);
            } else {
              urls[i].status = 0;
            }
          } else {
            urls[i].status = 0;
          }
        } else {
          urls[i].status = 0;
        }
      }
    }

    sleep(1);
  }

  return 0;
}