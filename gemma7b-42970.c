//Gemma-7B DATASET v1.0 Category: Text to Morse code conversion ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char **Morse_code_table = {".-", "-...", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-----"};

void convert_to_morse(char *str)
{
    int i = 0;
    char *word = strtok(str, " ");
    while (word)
    {
        for (i = 0; i < strlen(word); i++)
        {
            char letter = word[i];
            switch (letter)
            {
                case 'a':
                    printf("%s", Morse_code_table[0]);
                    break;
                case 'b':
                    printf("%s", Morse_code_table[1]);
                    break;
                case 'c':
                    printf("%s", Morse_code_table[2]);
                    break;
                case 'd':
                    printf("%s", Morse_code_table[3]);
                    break;
                case 'e':
                    printf("%s", Morse_code_table[4]);
                    break;
                case 'f':
                    printf("%s", Morse_code_table[5]);
                    break;
                case 'g':
                    printf("%s", Morse_code_table[6]);
                    break;
                case 'h':
                    printf("%s", Morse_code_table[7]);
                    break;
                case 'i':
                    printf("%s", Morse_code_table[8]);
                    break;
                case 'j':
                    printf("%s", Morse_code_table[9]);
                    break;
                case 'k':
                    printf("%s", Morse_code_table[10]);
                    break;
                case 'l':
                    printf("%s", Morse_code_table[11]);
                    break;
                case 'm':
                    printf("%s", Morse_code_table[12]);
                    break;
                case 'n':
                    printf("%s", Morse_code_table[13]);
                    break;
                case 'o':
                    printf("%s", Morse_code_table[14]);
                    break;
                case 'p':
                    printf("%s", Morse_code_table[15]);
                    break;
                case 'q':
                    printf("%s", Morse_code_table[16]);
                    break;
                case 'r':
                    printf("%s", Morse_code_table[17]);
                    break;
                case 's':
                    printf("%s", Morse_code_table[18]);
                    break;
                case 't':
                    printf("%s", Morse_code_table[19]);
                    break;
                case 'u':
                    printf("%s", Morse_code_table[20]);
                    break;
                case 'v':
                    printf("%s", Morse_code_table[21]);
                    break;
                case 'w':
                    printf("%s", Morse_code_table[22]);
                    break;
                case 'x':
                    printf("%s", Morse_code_table[23]);
                    break;
                case 'y':
                    printf("%s", Morse_code_table[24]);
                    break;
                case 'z':
                    printf("%s", Morse_code_table[25]);
                    break;
                default:
                    printf("Error!");
                    break;
            }
            printf(" ");
        }
        word = strtok(NULL, " ");
    }
    printf("\n");
}

int main()
{
    char str[] = "Hello, world!";
    convert_to_morse(str);
    return 0;
}