//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_CHAR 1000
#define MAX_WORDS 100

void generate_message(char *message) {
    int fd, i, j, word_count = 0;
    char quote[MAX_CHAR], word[MAX_CHAR], *phrases[MAX_WORDS];
    struct stat file_stat;

    fd = open("inspiring_quotes.txt", O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (read(fd, quote, MAX_CHAR) > 0) {
        sscanf(quote, "%s%s", word, NULL);
        if (strlen(word) > 0) {
            phrases[word_count++] = strdup(word);
        }
    }

    close(fd);

    for (i = 0; i < word_count; i++) {
        for (j = i + 1; j < word_count; j++) {
            if (strcmp(phrases[i], phrases[j]) < 0) {
                char *temp = phrases[i];
                phrases[i] = phrases[j];
                phrases[j] = temp;
            }
        }
    }

    strcpy(message, phrases[0]);
    strcat(message, " ");

    for (i = 1; i < word_count; i++) {
        strcat(message, phrases[i]);
        strcat(message, " ");
    }

    for (i = 0; i < word_count; i++) {
        free(phrases[i]);
    }
    free(phrases);

    printf("%s\n", message);
}

int main() {
    char message[MAX_CHAR];

    generate_message(message);

    return EXIT_SUCCESS;
}