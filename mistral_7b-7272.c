//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <signal.h>

#define NUM_FORTUNES 10
#define FORTUNE_SIZE 100

typedef struct {
    char fortune[FORTUNE_SIZE];
} Fortune;

void read_fortune_file(const char *filename, Fortune fortunes[NUM_FORTUNES]) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening fortune file");
        exit(EXIT_FAILURE);
    }

    char fortune_buf[FORTUNE_SIZE];
    for (int i = 0; i < NUM_FORTUNES; i++) {
        size_t n = read(fd, fortune_buf, FORTUNE_SIZE);
        if (n <= 0) {
            perror("Error reading fortune file");
            exit(EXIT_FAILURE);
        }

        fortunes[i].fortune[strcspn(fortune_buf, "\n")] = '\0';
        strcpy(fortunes[i].fortune, fortune_buf);
    }

    close(fd);
}

void print_fortune(const Fortune *fortune) {
    printf("Behold, mortal! The wisdom of the ages shall be revealed unto thee:\n");
    printf("%s\n", fortune->fortune);
}

void interrupt_handler(int signum) {
    printf("\nThou hast chosen to leave this mortal plane prematurely.\n");
    exit(EXIT_SUCCESS);
}

int main() {
    signal(SIGINT, interrupt_handler);

    Fortune fortunes[NUM_FORTUNES];
    char *fortune_filename = "fortunes.txt";

    read_fortune_file(fortune_filename, fortunes);

    printf("Welcome, brave adventurer! I, the Automated Fortune Teller 3000, shall reveal unto thee the secrets of the universe!\n");
    printf("Ponder deeply on this question, for the answer shall guide thee on thy quest:\n");
    printf("What is the meaning of life?\n");
    printf("Now, close thine eyes and focus thy mind...\n");
    sleep(5); // Let the user contemplate the question

    int random_number = rand() % NUM_FORTUNES;
    print_fortune(&fortunes[random_number]);

    printf("\nThy quest hath come to an end. May the wisdom of the fortune guide thee on thy journey through life.\n");

    return EXIT_SUCCESS;
}