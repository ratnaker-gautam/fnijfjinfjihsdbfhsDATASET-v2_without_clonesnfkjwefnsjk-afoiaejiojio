//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/mman.h>

#define BUF_SIZE 1024
#define TEXT_SIZE 1024 * 1024
#define CHUNK_SIZE 128

typedef struct {
    char *data;
    size_t len;
    size_t alloc;
} string;

string str_new(void) {
    string s;
    s.data = mmap(NULL, TEXT_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (s.data == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    s.len = 0;
    s.alloc = TEXT_SIZE;
    return s;
}

void str_append(string *s, const char *str, size_t len) {
    size_t new_len = s->len + len;
    if (new_len > s->alloc) {
        void *new_data;
        size_t new_alloc = new_len + CHUNK_SIZE;

        new_data = mmap(NULL, new_alloc, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
        if (new_data == MAP_FAILED) {
            perror("mmap");
            exit(EXIT_FAILURE);
        }

        memcpy(new_data, s->data, s->len);
        munmap(s->data, s->alloc);
        s->data = new_data;
        s->alloc = new_alloc;
    }

    memcpy(s->data + s->len, str, len);
    s->len = new_len;
}

void str_free(string *s) {
    if (s->data) {
        munmap(s->data, s->alloc);
    }
}

void text_scramble(string *s) {
    for (size_t i = 0; i < s->len; i++) {
        char c = s->data[i];
        size_t j = rand() % s->len;
        s->data[i] = s->data[j];
        s->data[j] = c;
    }
}

int main() {
    int fd;
    char *filename = "input.txt";
    string text;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    ssize_t read_bytes;
    char buf[BUF_SIZE];
    while ((read_bytes = read(fd, buf, BUF_SIZE)) > 0) {
        text = str_new();
        str_append(&text, buf, read_bytes);
    }
    close(fd);

    text_scramble(&text);

    fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    write(fd, text.data, text.len);
    close(fd);

    str_free(&text);

    return 0;
}