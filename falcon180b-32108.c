//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_COUNT 100

// structure to hold a fortune
typedef struct {
    char *text;
    int length;
} fortune_t;

// function prototypes
void generate_fortunes(fortune_t fortunes[]);
void print_fortune(const fortune_t *fortune);

int main() {
    srand(time(NULL));

    // create an array to hold the fortunes
    fortune_t fortunes[FORTUNE_COUNT];

    // generate the fortunes
    generate_fortunes(fortunes);

    // print a random fortune
    int index = rand() % FORTUNE_COUNT;
    print_fortune(&fortunes[index]);

    return 0;
}

// generates the fortunes
void generate_fortunes(fortune_t fortunes[]) {
    fortunes[0].text = "You will meet someone special today.";
    fortunes[0].length = strlen(fortunes[0].text);

    fortunes[1].text = "A pleasant surprise awaits you.";
    fortunes[1].length = strlen(fortunes[1].text);

    fortunes[2].text = "You will have a successful day.";
    fortunes[2].length = strlen(fortunes[2].text);

    // add more fortunes here...
}

// prints a fortune
void print_fortune(const fortune_t *fortune) {
    printf("Your fortune: %s\n", fortune->text);
}