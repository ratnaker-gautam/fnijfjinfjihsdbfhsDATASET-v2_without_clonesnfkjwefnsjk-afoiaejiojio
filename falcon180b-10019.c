//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

char words[MAX_WORDS][WORD_LENGTH] = {
    "algorithm",
    "binary",
    "code",
    "compile",
    "debug",
    "encrypt",
    "firewall",
    "garbage",
    "hack",
    "internet",
    "java",
    "kernel",
    "linux",
    "memory",
    "network",
    "object",
    "packet",
    "queue",
    "router",
    "shell",
    "tcp/ip",
    "unix",
    "virus",
    "worm",
    "xml",
    "yahoo",
    "zip"
};

int main() {
    srand(time(0));
    int index, correct = 0, incorrect = 0;

    printf("Welcome to the Turing Typing Test!\n");
    printf("You will be tested on your ability to type words related to computer science.\n");
    printf("You have %d seconds to type as many words as possible.\n", 60);

    for (int i = 0; i < 60; i++) {
        index = rand() % MAX_WORDS;
        printf("%s ", words[index]);
        fflush(stdout);
        sleep(1);
    }

    printf("\n");
    printf("Your results:\n");
    printf("Correct words: %d\n", correct);
    printf("Incorrect words: %d\n", incorrect);

    return 0;
}