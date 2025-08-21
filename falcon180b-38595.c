//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

// Structure to hold a fortune
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generate_fortunes(Fortune fortunes[]);
void print_fortune(const Fortune *fortune);

int main() {
    Fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    do {
        printf("Enter your choice (1-%d): ", NUM_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(&fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}

// Generate random fortunes and store them in an array
void generate_fortunes(Fortune fortunes[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = rand() % 80 + 1;
        for (int j = 0; j < fortunes[i].length; j++) {
            fortunes[i].text[j] = rand() % 26 + 'a';
        }
        fortunes[i].text[fortunes[i].length - 1] = '\0';
    }
}

// Print a fortune
void print_fortune(const Fortune *fortune) {
    printf("%s\n", fortune->text);
}