//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LINE_LENGTH 20
#define POEM_LENGTH 100

// Define the poem text as an array of strings
const char *poem[] = {
    "In the moonlight, my heart doth sing",
    "A sweet melody, a joyous thing",
    "The stars up above, they twinkle and wink",
    "As I think of love, my heart does blink",
    "The wind whispers secrets, in my ear",
    "Of a world full of wonder, and love so dear",
    "So let us dance, under the stars so bright",
    "And cherish this night, with all our might",
};

int main() {
    // Generate a random line from the poem array
    int line = rand() % POEM_LENGTH;
    char *line_text = poem[line];

    // Print the line, with each word on a separate line
    for (int i = 0; i < strlen(line_text); i++) {
        putchar(line_text[i] == ' ' ? ' ' : line_text[i]);
    }

    // Print a blank line
    putchar('\n');

    // Repeat the process until the poem is finished
    while (line != POEM_LENGTH) {
        line = rand() % POEM_LENGTH;
        line_text = poem[line];
        print_line(line_text);
    }

    return 0;
}

// Print a line of text, with each word on a separate line
void print_line(char *line) {
    for (int i = 0; line[i] != '\0'; i++) {
        putchar(line[i] == ' ' ? ' ' : line[i]);
    }
    putchar('\n');
}