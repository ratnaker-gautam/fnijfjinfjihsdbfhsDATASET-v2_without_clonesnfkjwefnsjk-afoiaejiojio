//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SEED_FILE "/dev/urandom"
#define THEORY_FILE "theories.dat"

#define MAX_THEORIES 10000

typedef struct {
    char name[256];
    char description[1024];
} theory_t;

int main(int argc, char **argv) {
    int fd, i, j;
    theory_t *theories;
    char buf[4096];

    // Initialize random seed
    fd = open(SEED_FILE, O_RDONLY);
    read(fd, buf, sizeof(buf));
    close(fd);
    srandom(atoi(buf));

    // Load theories from file
    fd = open(THEORY_FILE, O_RDONLY);
    theories = (theory_t *)mmap(NULL, sizeof(theory_t) * MAX_THEORIES, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);

    // Generate random theory index
    i = random() % MAX_THEORIES;

    // Print selected theory
    printf("\nConspiracy Theory #%d:\n", i + 1);
    printf("%s\n", theories[i].name);
    printf("%s\n", theories[i].description);

    // Generate random quote
    j = random() % 10;
    switch (j) {
        case 0:
            printf("--\"%s\"--\n", "The truth is out there, but they don't want you to find it.");
            break;
        case 1:
            printf("--\"%s\"--\n", "Those who can make you believe absurdities, can make you commit atrocities.");
            break;
        case 2:
            printf("--\"%s\"--\n", "The further a society drifts from the truth, the more it will hate those who speak it.");
            break;
        case 3:
            printf("--\"%s\"--\n", "If you want to keep a secret, you must also hide it from yourself.");
            break;
        case 4:
            printf("--\"%s\"--\n", "The greatest danger to any government is its own people.");
            break;
        case 5:
            printf("--\"%s\"--\n", "If you're not careful, the newspapers will have you hating the people who are being oppressed, and loving the people who are doing the oppressing.");
            break;
        case 6:
            printf("--\"%s\"--\n", "The only thing necessary for the triumph of evil is for good men to do nothing.");
            break;
        case 7:
            printf("--\"%s\"--\n", "Truth is treason in the empire of lies.");
            break;
        case 8:
            printf("--\"%s\"--\n", "A lie told often enough becomes the truth.");
            break;
        case 9:
            printf("--\"%s\"--\n", "The biggest mistake is believing it is impossible.");
            break;
        default:
            printf("--\"%s\"--\n", "I told you so.");
            break;
    }

    // Free memory
    munmap(theories, sizeof(theory_t) * MAX_THEORIES);

    return 0;
}