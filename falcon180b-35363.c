//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Define the structure for a fortune
typedef struct {
    char text[80];
    int length;
} FORTUNE;

// Function prototypes
void load_fortunes(FORTUNE fortunes[]);
int get_random_index(int max);

int main() {
    FORTUNE fortunes[MAX_FORTUNES];
    int num_fortunes, i;

    // Load the fortunes
    load_fortunes(fortunes);
    num_fortunes = sizeof(fortunes) / sizeof(FORTUNE);

    // Print a random fortune
    printf("Your fortune: %s\n", fortunes[get_random_index(num_fortunes)].text);

    return 0;
}

// Load the fortunes from a file
void load_fortunes(FORTUNE fortunes[]) {
    FILE *fp;
    char line[80];
    int count = 0;

    // Open the file
    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    // Read the fortunes into the array
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_FORTUNES) {
            printf("Warning: too many fortunes in file.\n");
            break;
        }
        strcpy(fortunes[count].text, line);
        fortunes[count].length = strlen(line);
        count++;
    }

    // Close the file
    fclose(fp);
}

// Get a random index within the given range
int get_random_index(int max) {
    return rand() % max;
}