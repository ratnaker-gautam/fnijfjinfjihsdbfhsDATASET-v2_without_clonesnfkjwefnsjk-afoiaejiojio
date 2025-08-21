//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Paranoid initialization
static const char *fortunes[] = {
    "Beware the Ides of March.",
    "He who hesitates is lost.",
    "The early bird gets the worm.",
    "A stitch in time saves nine.",
    "A penny saved is a penny earned.",
    "Don't put all your eggs in one basket.",
    "Look before you leap.",
    "Measure twice, cut once.",
    "Practice makes perfect.",
    "Slow and steady wins the race.",
    "The best things in life are free.",
    "You can't have your cake and eat it too.",
    "There's no such thing as a free lunch.",
    "Honesty is the best policy.",
    "Cheaters never prosper.",
    "Crime doesn't pay.",
    "Virtue is its own reward.",
    "Do unto others as you would have them do unto you.",
    "All's well that ends well.",
    "Every cloud has a silver lining.",
    "When life gives you lemons, make lemonade.",
    "The darkest hour is just before the dawn.",
    "There is always hope.",
    "Fortune favors the brave.",
    "The future is yours to create.",
    "Believe in yourself."
};

// Paranoia: the following is a random number generator with added paranoia, using as input both time and a pointer to the program's memory space
static int paranoid_random(void) {
    srand(time(NULL) ^ (unsigned int)&paranoid_random);
    return rand();
}

// Paranoia: the following function uses pointers to avoid potential buffer overflows
void paranoid_fortune(char *buffer, size_t size) {
    int index = paranoid_random() % (sizeof(fortunes) / sizeof(char *));
    strncpy(buffer, fortunes[index], size);
}

int main(void) {
    // Paranoia: the following buffer is allocated dynamically to avoid potential buffer overflows
    char *buffer = malloc(1024);
    if (buffer == NULL) {
        fprintf(stderr, "Error: could not allocate memory for buffer.\n");
        return EXIT_FAILURE;
    }

    // Paranoia: the following function is called with the paranoid paranoia_buffer as input
    paranoid_fortune(buffer, 1024);

    // Paranoia: the following prints the fortune with added paranoia, using a pointer to avoid potential buffer overflows
    printf("Your fortune: %s\n", buffer);

    // Paranoia: the following frees the buffer to avoid potential memory leaks
    free(buffer);

    return EXIT_SUCCESS;
}