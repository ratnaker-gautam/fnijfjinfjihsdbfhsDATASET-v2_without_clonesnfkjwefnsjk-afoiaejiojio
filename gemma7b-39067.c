//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

void text_to_ascii(char text)
{
    int ascii_value = (int)text;
    switch (ascii_value)
    {
        case 97:
            printf("(\u24B8)");
            break;
        case 98:
            printf("(\u24B9)");
            break;
        case 99:
            printf("(\u24BA)");
            break;
        case 100:
            printf("(\u24BB)");
            break;
        case 101:
            printf("(\u24BC)");
            break;
        case 102:
            printf("(\u24BD)");
            break;
        case 103:
            printf("(\u24BE)");
            break;
        case 104:
            printf("(\u24BF)");
            break;
        case 105:
            printf("(\u24C0)");
            break;
        case 106:
            printf("(\u24C1)");
            break;
        default:
            printf("%c", text);
    }
}

int main()
{
    char text[100];
    printf("Enter text: ");
    fgets(text, 100, stdin);

    for (int i = 0; text[i] != '\0'; i++)
    {
        text_to_ascii(text[i]);
    }

    printf("\n");

    return 0;
}