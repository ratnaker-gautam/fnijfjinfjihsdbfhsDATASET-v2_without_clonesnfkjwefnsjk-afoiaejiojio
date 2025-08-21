//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define SURPRISED_LENGTH 100

void surprise(void);

int main(void)
{
    printf("Oh my gosh, I can't believe it! \n");
    surprise();
    printf("Wow, that was so unexpected! \n");
    return 0;
}

void surprise(void)
{
    int i, j, k, l;
    char str[SURPRISED_LENGTH];
    char uppercase[SURPRISED_LENGTH];
    char lowercase[SURPRISED_LENGTH];
    char special[SURPRISED_LENGTH];

    // Generate a random string
    for (i = 0; i < SURPRISED_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }

    // Convert the string to uppercase
    for (i = 0; i < SURPRISED_LENGTH; i++) {
        uppercase[i] = toupper(str[i]);
    }

    // Convert the string to lowercase
    for (i = 0; i < SURPRISED_LENGTH; i++) {
        lowercase[i] = tolower(str[i]);
    }

    // Add special characters
    for (i = 0; i < SURPRISED_LENGTH; i++) {
        special[i] = '!';
    }

    // Print the surprise
    printf("Oh my gosh, it looks like %s %s %s %s!\n", uppercase, lowercase, special, str);

    // Wait for a reaction
    system("pause");
}