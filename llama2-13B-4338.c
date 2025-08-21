//LLAMA2-13B DATASET v1.0 Category: RAM usage monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#define MMAP_SIZE 1024 * 1024
#define MMAP_COUNT 10

struct mmap_info {
    void *addr;
    size_t size;
    int fd;
};

static void *mmap_list[MMAP_COUNT];
static size_t mmap_size[MMAP_COUNT];
static int mmap_fd[MMAP_COUNT];

void init_mmap() {
    size_t i;
    for (i = 0; i < MMAP_COUNT; i++) {
        mmap_list[i] = mmap(NULL, MMAP_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (mmap_list[i] == MAP_FAILED) {
            perror("mmap");
            exit(EXIT_FAILURE);
        }
        mmap_size[i] = MMAP_SIZE;
        mmap_fd[i] = -1;
    }
}

void print_mmap_info() {
    size_t i;
    for (i = 0; i < MMAP_COUNT; i++) {
        printf("MMAP %d: %p - %zu\n", i, mmap_list[i], mmap_size[i]);
    }
}

void *get_mmap_addr(size_t size) {
    size_t i;
    for (i = 0; i < MMAP_COUNT; i++) {
        if (mmap_size[i] >= size) {
            return mmap_list[i];
        }
    }
    return NULL;
}

void free_mmap(void *addr) {
    size_t i;
    for (i = 0; i < MMAP_COUNT; i++) {
        if (mmap_list[i] == addr) {
            munmap(mmap_list[i], mmap_size[i]);
            mmap_list[i] = NULL;
            mmap_size[i] = 0;
            break;
        }
    }
}

int main() {
    init_mmap();

    while (1) {
        size_t used_memory = 0;
        for (size_t i = 0; i < MMAP_COUNT; i++) {
            void *addr = get_mmap_addr(mmap_size[i]);
            if (addr) {
                used_memory += mmap_size[i];
                free_mmap(addr);
            }
        }

        printf("Used memory: %zu\n", used_memory);

        // Do some magic here to simulate RAM usage
        for (size_t i = 0; i < MMAP_COUNT; i++) {
            if (mmap_list[i]) {
                size_t random_size = random() % (MMAP_SIZE / 2);
                mmap_size[i] -= random_size;
                memmove(mmap_list[i], mmap_list[i] + random_size, mmap_size[i]);
            }
        }

        sleep(1);
    }

    return 0;
}