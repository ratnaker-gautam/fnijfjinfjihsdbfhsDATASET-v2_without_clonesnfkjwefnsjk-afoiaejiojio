//Code Llama-13B DATASET v1.0 Category: System administration ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to print a random joke
void print_joke() {
    char* jokes[] = {
        "Why did the computer go to the doctor? It had a virus!",
        "Why did the computer go to the gym? To get some bytes!",
        "Why did the computer go to the party? To get some bits!",
        "Why did the computer go to the coffee shop? To get some Java!",
        "Why did the computer go to the library? To get some code!"
    };
    int index = rand() % (sizeof(jokes) / sizeof(char*));
    printf("%s\n", jokes[index]);
}

// Function to print a random quote
void print_quote() {
    char* quotes[] = {
        "A computer once beat me at chess, but it was no match for me at kickboxing.",
        "I think the reason why computers are so powerful is because they can calculate things that we don't want to.",
        "The most amazing thing about computers is that they can do everything, except for IKEA furniture assembly.",
        "Computers are like old people. They're always grumpy and slow.",
        "I'm not a programmer, I'm just a computer that can do things like other computers."
    };
    int index = rand() % (sizeof(quotes) / sizeof(char*));
    printf("%s\n", quotes[index]);
}

// Function to print a random funny face
void print_face() {
    char* faces[] = {
        ":) :D ;D :P =D :')",
        "=) :} :S >_<",
        ";) >:O ^_^",
        ":O :| :/",
        ":/ :'( :|",
        ">_< ;_;"
    };
    int index = rand() % (sizeof(faces) / sizeof(char*));
    printf("%s\n", faces[index]);
}

// Main function
int main() {
    srand(time(NULL));
    print_joke();
    print_quote();
    print_face();
    return 0;
}