//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <aio.h>
#include <errno.h>

#define BUF_SIZE 1024

struct word_count {
    int count;
    char *word;
};

struct word_count_list {
    struct word_count *words;
    int size;
    int capacity;
};

struct word_count_list *word_count_list_new() {
    struct word_count_list *list = malloc(sizeof(struct word_count_list));
    if (!list) {
        return NULL;
    }

    list->words = NULL;
    list->size = 0;
    list->capacity = 0;

    return list;
}

void word_count_list_free(struct word_count_list *list) {
    if (!list) {
        return;
    }

    for (int i = 0; i < list->size; i++) {
        free(list->words[i].word);
    }

    free(list->words);
    free(list);
}

int word_count_list_add(struct word_count_list *list, char *word) {
    if (!list || !word) {
        return -1;
    }

    if (list->size >= list->capacity) {
        list->capacity = list->capacity ? list->capacity * 2 : 4;
        list->words = realloc(list->words, list->capacity * sizeof(struct word_count));
        if (!list->words) {
            return -1;
        }
    }

    list->words[list->size].word = strdup(word);
    if (!list->words[list->size].word) {
        return -1;
    }
    list->words[list->size].count = 1;
    list->size++;

    return 0;
}

int word_count_list_increment(struct word_count_list *list, char *word) {
    if (!list || !word) {
        return -1;
    }

    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->words[i].word, word) == 0) {
            list->words[i].count++;
            return 0;
        }
    }

    return word_count_list_add(list, word);
}

int word_count_list_print(struct word_count_list *list) {
    if (!list) {
        return -1;
    }

    for (int i = 0; i < list->size; i++) {
        printf("%s: %d\n", list->words[i].word, list->words[i].count);
    }

    return 0;
}

int word_count_file(char *filename) {
    struct word_count_list *list = word_count_list_new();
    if (!list) {
        return -1;
    }

    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("open");
        word_count_list_free(list);
        return -1;
    }

    char buf[BUF_SIZE];
    int n;

    while ((n = read(fd, buf, BUF_SIZE)) > 0) {
        char *word = strtok(buf, " ,.-!?\n");
        while (word) {
            if (word_count_list_increment(list, word) != 0) {
                word_count_list_free(list);
                close(fd);
                return -1;
            }
            word = strtok(NULL, " ,.-!?\n");
        }
    }

    if (n < 0) {
        perror("read");
        word_count_list_free(list);
        close(fd);
        return -1;
    }

    close(fd);

    word_count_list_print(list);

    word_count_list_free(list);

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    return word_count_file(argv[1]);
}