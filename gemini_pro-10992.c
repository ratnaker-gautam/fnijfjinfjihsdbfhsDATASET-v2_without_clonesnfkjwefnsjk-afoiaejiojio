//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <errno.h>
#include <semaphore.h>
#include <pthread.h>

#define SEM_NAME "/my_sem"

static void error(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <src file> <dst file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  sem_t *sem;

  if (sem_open(SEM_NAME, O_CREAT | O_EXCL, 0644, 1) == SEM_FAILED) {
    if (errno == EEXIST) {
      sem = sem_open(SEM_NAME, 0);
      if (sem == SEM_FAILED)
        error("sem_open");
    } else {
      error("sem_open");
    }
  }

  int src_fd = open(argv[1], O_RDONLY);
  if (src_fd == -1)
    error("open");

  struct stat src_stat;
  if (fstat(src_fd, &src_stat) == -1)
    error("fstat");

  int dst_fd = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
  if (dst_fd == -1)
    error("open");

  if (ftruncate(dst_fd, src_stat.st_size) == -1)
    error("ftruncate");

  void *src_map = mmap(NULL, src_stat.st_size, PROT_READ, MAP_PRIVATE, src_fd, 0);
  if (src_map == MAP_FAILED)
    error("mmap");

  void *dst_map = mmap(NULL, src_stat.st_size, PROT_WRITE, MAP_SHARED, dst_fd, 0);
  if (dst_map == MAP_FAILED)
    error("mmap");

  pid_t pid = fork();
  if (pid < 0)
    error("fork");

  if (pid == 0) { // child process
    sem_wait(sem);
    memcpy(dst_map, src_map, src_stat.st_size);
    sem_post(sem);
    exit(EXIT_SUCCESS);
  } else { // parent process
    waitpid(pid, NULL, 0);
    sem_unlink(SEM_NAME);
    munmap(src_map, src_stat.st_size);
    munmap(dst_map, src_stat.st_size);
    close(src_fd);
    close(dst_fd);
  }

  return EXIT_SUCCESS;
}