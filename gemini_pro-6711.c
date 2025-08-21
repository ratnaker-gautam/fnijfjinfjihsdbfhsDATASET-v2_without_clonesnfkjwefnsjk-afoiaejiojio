//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <semaphore.h>

// Size of the shared memory segment
#define SHM_SIZE 1024

// Name of the semaphore
#define SEM_NAME "/my_semaphore"

int main() {
  // Create a shared memory segment
  int shm_fd = shm_open("/my_shm", O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
  if (shm_fd == -1) {
    perror("shm_open");
    exit(1);
  }

  // Resize the shared memory segment to the desired size
  if (ftruncate(shm_fd, SHM_SIZE) == -1) {
    perror("ftruncate");
    exit(1);
  }

  // Map the shared memory segment to the address space of the current process
  void *shm_ptr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
  if (shm_ptr == MAP_FAILED) {
    perror("mmap");
    exit(1);
  }

  // Create a semaphore
  sem_t *sem = sem_open(SEM_NAME, O_CREAT | O_EXCL, 0644, 0);
  if (sem == SEM_FAILED) {
    perror("sem_open");
    exit(1);
  }

  // Write a message to the shared memory segment
  strcpy(shm_ptr, "Hello from Process 1!");

  // Increment the semaphore to signal that the message is ready to be read
  sem_post(sem);

  // Wait for the semaphore to be decremented by the other process, indicating that the message has been read
  sem_wait(sem);

  // Close the shared memory segment and the semaphore
  close(shm_fd);
  sem_close(sem);

  return 0;
}