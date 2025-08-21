//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024
#define MAGIC_STR "This is a magic string!"

void print_magic(void);
void reverse_str(char *str);
void replace_str(char *str, const char *old_str, const char *new_str);

int main(void)
{
    char str[MAX_STR_LEN];
    char *p;

    // Generate a random string
    srand(time(NULL));
    for (p = str; p < str + MAX_STR_LEN; p++) {
        *p = 'a' + (rand() % 26);
    }

    // Print the original string
    print_magic();

    // Reverse the string
    reverse_str(str);

    // Replace some characters
    replace_str(str, "ae", "oe");

    // Print the modified string
    print_magic();

    return 0;
}

void print_magic(void)
{
    printf("%s\n", MAGIC_STR);
}

void reverse_str(char *str)
{
    char *p, *q;

    p = str;
    q = str + strlen(str) - 1;

    while (p < q) {
        char temp = *p;
        *p = *q;
        *q = temp;

        p++;
        q--;
    }
}

void replace_str(char *str, const char *old_str, const char *new_str)
{
    char *p;

    for (p = str; *p; p++) {
        if (*p == *old_str) {
            *p = *new_str;
        }
    }
}