//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define BUF_SIZE 1024

typedef struct {
    char *filename;
    FILE *fp;
    char buffer[BUF_SIZE];
    int buf_len;
    bool eof;
    pthread_mutex_t mutex;
} Reader;

void *read_thread(void *arg) {
    Reader *reader = (Reader *) arg;
    char c;

    while (true) {
        pthread_mutex_lock(&reader->mutex);
        if (reader->eof) {
            pthread_mutex_unlock(&reader->mutex);
            break;
        }
        c = fgetc(reader->fp);
        if (c == EOF) {
            reader->eof = true;
        } else {
            strncat(reader->buffer, &c, 1);
            reader->buf_len++;
        }
        pthread_mutex_unlock(&reader->mutex);
        usleep(100);
    }

    return NULL;
}

void print_buffer(char *buffer, int len) {
    int i;

    for (i = 0; i < len; i++) {
        if (buffer[i] == '\n') {
            printf("\n");
        } else {
            printf("%c", buffer[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    Reader reader;
    pthread_t thread_id;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    reader.filename = argv[1];
    reader.fp = fopen(reader.filename, "r");
    if (reader.fp == NULL) {
        printf("Error opening file %s\n", reader.filename);
        return 1;
    }

    reader.buf_len = 0;
    reader.eof = false;

    pthread_mutex_init(&reader.mutex, NULL);
    pthread_create(&thread_id, NULL, read_thread, &reader);

    while (!reader.eof) {
        pthread_mutex_lock(&reader.mutex);
        print_buffer(reader.buffer, reader.buf_len);
        pthread_mutex_unlock(&reader.mutex);
        usleep(100);
    }

    fclose(reader.fp);
    pthread_mutex_destroy(&reader.mutex);

    return 0;
}