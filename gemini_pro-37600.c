//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <dirent.h>
#include <time.h>
#include <syslog.h>
#include <signal.h>
#include <pthread.h>
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <openssl/bn.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>

#define MAX_BUF 1024
#define MAX_THREADS 10

static struct sockaddr_in server_addr;
static socklen_t addrlen = sizeof(server_addr);

static int listen_port = 5555;
static int threads = 5;

static int running = 0;

static pthread_t thread_pool[MAX_THREADS];

static void *thread_main(void *arg)
{
  int fd = (int)arg;
  char buf[MAX_BUF];
  int len;
  while ((len = recv(fd, buf, sizeof(buf), 0)) > 0) {
    if (len < 0) {
      perror("recv");
      break;
    }
    if (strncmp(buf, "shutdown", 8) == 0) {
      running = 0;
      break;
    }
    else if (strncmp(buf, "alert", 5) == 0) {
      syslog(LOG_WARNING, "Received alert: %s", buf);
    }
    else {
      printf("Received: %s", buf);
    }
  }
  close(fd);
  return NULL;
}

static void sig_handler(int sig)
{
  running = 0;
}

static int init_server()
{
  int fd;
  int reuse = 1;

  fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    perror("socket");
    return -1;
  }
  if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
    perror("setsockopt");
    return -1;
  }
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(listen_port);
  if (bind(fd, (struct sockaddr *)&server_addr, addrlen) < 0) {
    perror("bind");
    return -1;
  }
  if (listen(fd, threads) < 0) {
    perror("listen");
    return -1;
  }
  return fd;
}

static int init_threads()
{
  int i;
  int fd;

  fd = init_server();
  if (fd < 0) {
    return -1;
  }
  for (i = 0; i < threads; i++) {
    if (pthread_create(&thread_pool[i], NULL, thread_main, (void *)fd) != 0) {
      perror("pthread_create");
      return -1;
    }
  }
  return 0;
}

int main(int argc, char *argv[])
{
  openlog("ids", LOG_CONS | LOG_PID, LOG_SYSLOG);
  setlogmask(LOG_UPTO(LOG_WARNING));
  signal(SIGINT, sig_handler);
  signal(SIGTERM, sig_handler);
  init_threads();
  running = 1;
  while (running) {
    sleep(1);
  }
  closelog();
  return 0;
}