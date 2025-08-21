//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

typedef struct {
    char word[256];
    int count;
} Word;

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    
    char buf[512];
    int nread;
    Word *words = NULL;
    int word_count = 0;
    
    while ((nread = read(fd, buf, sizeof(buf))) > 0) {
        buf[nread] = '\0';
        int i = 0;
        while (buf[i]!= '\0') {
            if (isalpha(buf[i])) {
                if (words == NULL) {
                    words = (Word *)malloc(sizeof(Word));
                    words[0].word[0] = buf[i];
                    words[0].count = 1;
                    word_count++;
                } else {
                    Word *new_word = (Word *)malloc(sizeof(Word));
                    strncpy(new_word->word, buf + i, sizeof(new_word->word) - 1);
                    new_word->count = 1;
                    words = realloc(words, (word_count + 1) * sizeof(Word));
                    words[word_count].word[0] = buf[i];
                    words[word_count].count = 1;
                    word_count++;
                }
            }
            i++;
        }
    }
    close(fd);
    
    printf("Word Frequency:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    
    free(words);
    
    return 0;
}