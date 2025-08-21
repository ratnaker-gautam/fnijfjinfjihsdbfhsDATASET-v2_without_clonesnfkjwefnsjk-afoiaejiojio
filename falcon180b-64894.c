//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define WORD_LENGTH_MIN 4
#define WORD_LENGTH_MAX 10

char *words[MAX_WORDS] = {
    "hello",
    "world",
    "programming",
    "linux",
    "kernel",
    "c",
    "cpp",
    "java",
    "python",
    "ruby",
    "javascript",
    "php",
    "perl",
    "lua",
    "go",
    "rust",
    "swift",
    "typescript",
    "haskell",
    "pascal",
    "fortran",
    "asm",
    "sql",
    "html",
    "css",
    "xml",
    "json",
    "yaml",
    "markdown",
    "latex",
    "awk",
    "sed",
    "bash",
    "zsh",
    "awk",
    "sed",
    "make",
    "git",
    "svn",
    "mercurial",
    "docker",
    "kubernetes",
    "ansible",
    "puppet",
    "chef",
    "vagrant",
    "virtualbox",
    "vmware",
    "oracle",
    "mysql",
    "postgresql",
    "mongodb",
    "redis"
};

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int num_words = rand() % MAX_WORDS + 1;
    int word_lengths[num_words];
    for (int i = 0; i < num_words; i++) {
        word_lengths[i] = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;
    }

    printf("Welcome to the Linus Torvalds Typing Speed Test!\n");
    printf("You will be typing %d words with lengths between %d and %d characters.\n", num_words, WORD_LENGTH_MIN, WORD_LENGTH_MAX);
    printf("Press enter to begin...\n");
    getchar();

    int correct_words = 0;
    int total_words = 0;
    for (int i = 0; i < num_words; i++) {
        char word[word_lengths[i] + 1];
        strcpy(word, words[i]);
        printf("%s ", word);
        fflush(stdout);

        char input[word_lengths[i] + 1];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(word, input) == 0) {
            correct_words++;
        }
        total_words++;
    }

    int wpm = (total_words * 60) / (5 * num_words);
    printf("\nYou typed %d words correctly out of %d (%d%%).\n", correct_words, num_words, (int)((float)correct_words / num_words * 100));
    printf("Your typing speed is %d words per minute.\n", wpm);

    return 0;
}