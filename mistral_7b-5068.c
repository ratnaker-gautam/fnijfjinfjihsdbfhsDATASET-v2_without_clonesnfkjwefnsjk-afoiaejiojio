//MISTRAL-7B DATASET v1.0 Category: Prime Number Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#include <math.h>

#define MAX_PRIMES 1000
#define FREQ_MIN 31
#define FREQ_MAX 10000
#define SAMPLE_RATE 44100
#define BUFFER_SIZE (1024 * 2)

typedef struct {
    int prime;
    double freq;
} Note;

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }

    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

void play_note(double freq) {
    pid_t pid = fork();

    if (pid == 0) {
        char *args[] = { "play", "-nq", "-r", "44100", "-t", "1s", "-p", "8", NULL };
        args[3] = malloc(10);
        snprintf(args[3], 10, "%d", (int) (SAMPLE_RATE / freq));

        execvp("play", args);
        perror("Error: Unable to execute play command");
        exit(1);
    }

    wait(NULL);
}

int main() {
    srand(time(NULL));

    Note notes[MAX_PRIMES];

    int count = 0;
    for (int i = 0; count < MAX_PRIMES; i++) {
        if (is_prime(i)) {
            notes[count].prime = i;
            notes[count].freq = (double) (i * log(i) / log(2));
            count++;
        }
    }

    printf("Found %d prime numbers:\n", count);

    for (int i = 0; i < count; i++) {
        printf("%d: %.2f Hz\n", notes[i].prime, notes[i].freq);
        play_note(notes[i].freq);
    }

    return 0;
}