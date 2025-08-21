//Falcon2-11B DATASET v1.0 Category: Cat Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main()
{
    char source[100];
    char translation[100];
    
    printf("Enter a sentence in English: ");
    fgets(source, sizeof(source), stdin);
    
    printf("Enter the language you want to translate to: ");
    fgets(translation, sizeof(translation), stdin);
    
    int source_length = strlen(source);
    int translation_length = strlen(translation);
    
    for(int i = 0; i < source_length; i++)
    {
        if(isalpha(source[i]))
        {
            if(isupper(source[i]))
            {
                source[i] = toupper(source[i]);
            }
            else
            {
                source[i] = tolower(source[i]);
            }
        }
    }
    
    for(int i = 0; i < translation_length; i++)
    {
        if(isalpha(translation[i]))
        {
            if(isupper(translation[i]))
            {
                translation[i] = toupper(translation[i]);
            }
            else
            {
                translation[i] = tolower(translation[i]);
            }
        }
    }
    
    printf("Source: %s\n", source);
    printf("Translation: %s\n", translation);
    
    return 0;
}