//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100

// Fortune structure
typedef struct {
    char text[100];
    int length;
} Fortune;

// Function prototypes
int load_fortunes(Fortune fortunes[]);
Fortune get_random_fortune(Fortune fortunes[], int count);
void print_fortune(Fortune fortune);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int count;

    // Load fortunes from file
    count = load_fortunes(fortunes);

    if (count == 0) {
        printf("No fortunes found.\n");
        return 1;
    }

    // Get a random fortune
    Fortune fortune = get_random_fortune(fortunes, count);

    // Print the fortune
    print_fortune(fortune);

    return 0;
}

// Load fortunes from file
int load_fortunes(Fortune fortunes[]) {
    FILE *file;
    char line[100];
    int count = 0;

    // Open file for reading
    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error opening fortunes file.\n");
        return 0;
    }

    // Read each line into an array
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (count >= MAX_FORTUNES) {
            printf("Too many fortunes in file.\n");
            break;
        }

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Copy line to fortune struct
        strcpy(fortunes[count].text, line);
        fortunes[count].length = strlen(line);

        // Increment count
        count++;
    }

    // Close file
    fclose(file);

    return count;
}

// Get a random fortune from the array
Fortune get_random_fortune(Fortune fortunes[], int count) {
    int index;

    // Generate random index
    srand(time(NULL));
    index = rand() % count;

    return fortunes[index];
}

// Print the fortune
void print_fortune(Fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}