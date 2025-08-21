//Falcon2-11B DATASET v1.0 Category: Error handling ; Style: protected
#include<stdio.h>
#include<stdlib.h>

int main()
{
    char* a = "Hello World";
    char* b = "World";
    char* c = "Hello";
    char* d = "World";
    char* e = "Hello ";
    char* f = "World ";
    
    printf("a = %s\n", a);
    printf("b = %s\n", b);
    printf("c = %s\n", c);
    printf("d = %s\n", d);
    printf("e = %s\n", e);
    printf("f = %s\n", f);
    
    // Check if a is null
    if(a == NULL)
    {
        printf("a is null\n");
        return 1;
    }
    
    // Check if b is null
    if(b == NULL)
    {
        printf("b is null\n");
        return 1;
    }
    
    // Check if c is null
    if(c == NULL)
    {
        printf("c is null\n");
        return 1;
    }
    
    // Check if d is null
    if(d == NULL)
    {
        printf("d is null\n");
        return 1;
    }
    
    // Check if e is null
    if(e == NULL)
    {
        printf("e is null\n");
        return 1;
    }
    
    // Check if f is null
    if(f == NULL)
    {
        printf("f is null\n");
        return 1;
    }
    
    return 0;
}