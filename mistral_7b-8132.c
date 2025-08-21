//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024
#define FRAGMENT_SIZE 64

char *frankenwords[FRAGMENT_SIZE];
int fragments_count = 0;

void process_file(char *filename) {
    int file_fd;
    char buffer[BUFFER_SIZE];
    char *token;

    file_fd = open(filename, O_RDONLY);
    if (file_fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    while (read(file_fd, buffer, BUFFER_SIZE) > 0) {
        token = strtok(buffer, " \t\n\r.,;:!?");
        while (token != NULL) {
            if (fragments_count >= FRAGMENT_SIZE) {
                realloc(frankenwords, (fragments_count + FRAGMENT_SIZE) * sizeof(char *));
            }
            frankenwords[fragments_count++] = token;
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    close(file_fd);
}

void create_monster(void) {
    int i;
    char *word;

    for (i = 0; i < fragments_count; i++) {
        word = frankenwords[i];
        switch (rand() % 3) {
            case 0:
                printf("%s%s", word, isupper(word[0]) ? " is reanimated..." : " comes back to life...");
                break;
            case 1:
                printf("%s%s", word, isupper(word[0]) ? " gains a sinister glow..." : " begins to pulsate...");
                break;
            case 2:
                printf("%s%s", word, isupper(word[0]) ? " mutates into a horrifying creature!" : " transforms into a grotesque form...");
                break;
        }
        free(frankenwords[i]);
    }

    printf("\nText reassembled into a terrifying monster!\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    process_file(argv[1]);
    create_monster();

    return 0;
}