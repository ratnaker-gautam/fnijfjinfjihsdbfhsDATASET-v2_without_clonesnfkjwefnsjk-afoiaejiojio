//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: paranoid
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

static void sanitize_input(char *str) {
    char *p = str;
    while (*p) {
        if (!isalnum(*p) && *p != ' ' && *p != '-') {
            *p = '_';
        }
        p++;
    }
}

static int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    char **words = NULL;
    size_t words_count = 0;
    size_t words_capacity = 0;

    char buf[1024];
    while (fgets(buf, sizeof(buf), fp)) {
        char *word = strtok(buf, " \t\n");
        while (word) {
            sanitize_input(word);
            if (words_count == words_capacity) {
                words_capacity = words_capacity ? words_capacity * 2 : 16;
                words = realloc(words, words_capacity * sizeof(*words));
                if (!words) {
                    perror("realloc");
                    fclose(fp);
                    return EXIT_FAILURE;
                }
            }
            words[words_count++] = strdup(word);
            word = strtok(NULL, " \t\n");
        }
    }
    fclose(fp);

    qsort(words, words_count, sizeof(*words), compare_strings);

    for (size_t i = 0; i < words_count; i++) {
        printf("%s\n", words[i]);
        free(words[i]);
    }
    free(words);

    return EXIT_SUCCESS;
}