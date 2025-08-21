//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>

typedef struct {
  int fd;
  char *buf;
  size_t len;
} read_buf_t;

void *read_thread(void *arg) {
  read_buf_t *read_buf = (read_buf_t *)arg;
  ssize_t n = read(read_buf->fd, read_buf->buf, read_buf->len);
  if (n < 0) {
    perror("read");
    exit(EXIT_FAILURE);
  }
  read_buf->len = n;
  return NULL;
}

void *write_thread(void *arg) {
  read_buf_t *read_buf = (read_buf_t *)arg;
  ssize_t n = write(1, read_buf->buf, read_buf->len);
  if (n < 0) {
    perror("write");
    exit(EXIT_FAILURE);
  }
  return NULL;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  int fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  char buf[BUFSIZ];
  size_t len = sizeof(buf);

  sem_t sem;
  sem_init(&sem, 0, 0);

  pthread_t read_tid;
  read_buf_t read_buf = {fd, buf, len};
  if (pthread_create(&read_tid, NULL, read_thread, &read_buf) != 0) {
    perror("pthread_create");
    exit(EXIT_FAILURE);
  }

  pthread_t write_tid;
  if (pthread_create(&write_tid, NULL, write_thread, &read_buf) != 0) {
    perror("pthread_create");
    exit(EXIT_FAILURE);
  }

  sem_wait(&sem);

  pthread_join(read_tid, NULL);
  pthread_join(write_tid, NULL);

  close(fd);

  return EXIT_SUCCESS;
}