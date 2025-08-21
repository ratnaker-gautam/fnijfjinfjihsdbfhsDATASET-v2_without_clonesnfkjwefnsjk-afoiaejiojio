//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define WORD_COUNT_BUFFER_SIZE 1024

struct word_count {
    int count;
    char *word;
};

void init_word_count(struct word_count *word_counts) {
    memset(word_counts, 0, sizeof(struct word_count) * WORD_COUNT_BUFFER_SIZE);
}

void add_word_to_count(struct word_count *word_counts, const char *word) {
    int i = 0;
    while (word_counts[i].count != 0) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
        i++;
    }
    word_counts[i].word = word;
    word_counts[i].count = 1;
}

int get_word_count(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return -1;
    }

    struct stat stat_buf;
    fstat(fd, &stat_buf);
    off_t file_size = stat_buf.st_size;

    char *map = mmap(NULL, file_size, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED) {
        perror("Error mapping file");
        close(fd);
        return -1;
    }

    char *word_count_buffer = malloc(WORD_COUNT_BUFFER_SIZE * sizeof(struct word_count));
    init_word_count(word_count_buffer);

    for (off_t i = 0; i < file_size; i++) {
        char c = map[i];
        if (c == ' ' || c == '\t' || c == '\n') {
            continue;
        }

        char *word = map + i;
        add_word_to_count(word_count_buffer, word);
    }

    munmap(map, file_size);
    close(fd);

    struct word_count *word_counts = word_count_buffer;
    int word_count = 0;
    for (int i = 0; i < WORD_COUNT_BUFFER_SIZE; i++) {
        if (word_counts[i].count > 0) {
            word_count += word_counts[i].count;
        }
    }

    free(word_count_buffer);
    return word_count;
}

int main() {
    const char *filename = "example.txt";
    int word_count = get_word_count(filename);
    printf("Word count: %d\n", word_count);
    return 0;
}