//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ASCII art of a linked list */
char *ll_art[] = {
    "      _____",
    "     |     |",
    "  ___|_____|___",
    "|   | |     |   |",
    "|___| |_____|___|",
    "|   | |     |   |",
    "|___| |_____|___|",
    "|   | |     |   |",
    "|___| |_____|___|",
    "|   | |     |   |",
    "|___| |_____|___|",
    "|   | |     |   |",
    "|___| |_____|___|~~~~",
    0
};

/* ASCII art of a stack */
char *stack_art[] = {
    "     _____",
    "    |     |",
    " ___|_____|___",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |~~~~",
    0
};

/* ASCII art of a queue */
char *queue_art[] = {
    "     _____",
    "    |     |",
    " ___|_____|___",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |~~~~",
    0
};

/* ASCII art of a tree */
char *tree_art[] = {
    "        _____",
    "       |     |",
    "      -|_____|-",
    "     |   | |   |",
    "    -|___| |___|-",
    "   |   | | | |   |",
    "  -|___| | | |___|-",
    " |   | | | | | |   |",
    " |___| | | | | |___|",
    " |   | | | | | |   |",
    " |-|_| | | | | |_|-|",
    " |___| | | | | |___|",
    "|   | | | | | |   |",
    "|___| | | | | |___|",
    "|   | | | | | |   |",
    "|___| | | | | |___|",
    "|   | | | | | |   |",
    "|___| | | | | |___|",
    "|   | | | | | |   |",
    "|___| | | | | |___|",
    "|   | | | | | |   |",
    "|___| | | | | |___|~~~~",
    0
};

/* ASCII art of a graph */
char *graph_art[] = {
    "     _____",
    "    |     |",
    " ___|_____|___",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |",
    "|___| || ||___|",
    "|   | || ||   |~~~~",
    0
};

/* Print the ASCII art for a data structure */
void print_art(char **art)
{
    while (*art) {
        printf("%s\n", *art++);
    }
}

int main()
{
    /* Print the ASCII art for each data structure */
    printf("Linked list:\n");
    print_art(ll_art);

    printf("Stack:\n");
    print_art(stack_art);

    printf("Queue:\n");
    print_art(queue_art);

    printf("Tree:\n");
    print_art(tree_art);

    printf("Graph:\n");
    print_art(graph_art);

    return 0;
}