//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_DICT_SIZE 100000
#define WORD_SIZE 50
#define LINE_SIZE 1024

typedef struct {
    char word[WORD_SIZE];
    int used;
} dict_entry;

void load_dict(const char *path, dict_entry *dict) {
    int fd = open(path, O_RDONLY);
    char line[LINE_SIZE];
    char *token;
    int i = 0;

    while (read(fd, line, LINE_SIZE) > 0) {
        token = strtok(line, " \t\n\r\f");
        while (token != NULL) {
            strcpy(dict[i].word, token);
            dict[i].used = 0;
            i++;
            if (i >= MAX_DICT_SIZE) break;

            token = strtok(NULL, " \t\n\r\f");
        }
    }

    close(fd);
}

int check_word(const char *word, dict_entry *dict) {
    int i;

    for (i = 0; i < MAX_DICT_SIZE; i++) {
        if (dict[i].used && strcmp(word, dict[i].word) == 0)
            return 0;
    }

    for (i = 0; i < MAX_DICT_SIZE; i++) {
        if (!dict[i].used && strcmp(word, dict[i].word) == 0) {
            dict[i].used = 1;
            return 1;
        }
    }

    return -1;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <word>\n", argv[0]);
        exit(1);
    }

    dict_entry dict[MAX_DICT_SIZE];
    load_dict("dictionary.txt", dict);

    int result = check_word(argv[1], dict);

    if (result == 0) {
        printf("%s is a valid word.\n", argv[1]);
    } else if (result == -1) {
        printf("%s is not in the dictionary.\n", argv[1]);
    } else {
        printf("Error: dictionary overflow.\n");
    }

    return 0;
}