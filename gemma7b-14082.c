//Gemma-7B DATASET v1.0 Category: Error handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int result = 0;
    int a = 42, b = 21, c = 0;

    // This function is a mess
    int do_something_awful(int x)
    {
        if (x % 2 == 0)
        {
            return 1;
        }
        else
        {
            return -1;
        }
    }

    // Prepare for disaster
    c = do_something_awful(a);
    if (c == -1)
    {
        printf("Oh no, something terrible happened!\n");
        result = 1;
    }
    else if (c == 1)
    {
        printf("Congratulations, you won a prize!\n");
        result = 0;
    }
    else
    {
        printf("I'm not sure what happened, but it's not good.\n");
        result = 2;
    }

    // This is a really bad way to handle errors
    if (result == 1)
    {
        // Eat a banana
        printf("Mwahahaha! I'm eating a banana!\n");
    }
    else if (result == 2)
    {
        // Dance the Macarena
        printf("Time to dance the Macarena!\n");
    }
    else
    {
        // Sing a happy song
        printf("Sing along to 'Happy Birthday'!\n");
    }

    return 0;
}