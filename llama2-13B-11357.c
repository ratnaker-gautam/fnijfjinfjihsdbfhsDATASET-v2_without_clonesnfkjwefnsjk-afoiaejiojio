//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to represent a poem
struct poem {
    char *title;
    char *author;
    char *text;
};

// Define a function to sort poems based on their titles
void sort_poems(struct poem *poems, int num_poems) {
    int i, j, min_index;
    char *min_title;

    for (i = 0; i < num_poems - 1; i++) {
        // Find the smallest title
        min_index = i;
        for (j = i + 1; j < num_poems; j++) {
            if (strcmp(poems[j].title, poems[min_index].title) < 0) {
                min_index = j;
            }
        }

        // Swap the smallest title with the current title
        swap(poems[min_index].title, poems[i].title);
    }
}

// Define a function to swap two strings
void swap(char *a, char *b) {
    char temp[20];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

int main() {
    // Define an array of poems
    struct poem poems[5] = {
        {"The Love Song of J. Alfred Prufrock", "T.S. Eliot", "Let us go then, you and I,/When the evening is spread out against the sky./The yellow fog that rubs its back upon the window-panes,/The yellow sponge of the sea."},
        {"The Waste Land", "T.S. Eliot", "April is the cruellest month,/Breeding/Lilacs out of the dead land,/Spring where are you?"},
        {"The Raven", "Edgar Allan Poe", "Once upon a midnight dreary,/While I pondered, weak and weary,/Suddenly there came a tapping,/As of some one gently rapping,/Rapping at my chamber door."},
        {"Ode to a Nightingale", "John Keats", "Darkling I listen; and for many a time/I have been half in love with easeful Death,/Call'd him soft names in many a mused hour,/To die, - to sleep - to sleep."},
        {"Sonnet 18", "William Shakespeare", "Shall I compare thee to a summer's day?/Thou art more lovely and more temperate./Rough winds do shake the darling buds of May,/And summer's lease hath all too short a date."}
    };

    // Sort the poems based on their titles
    sort_poems(poems, 5);

    // Print the sorted poems
    for (int i = 0; i < 5; i++) {
        printf("%s, by %s\n", poems[i].title, poems[i].author);
    }

    return 0;
}