//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<math.h>

//Function to check if a given string is a spam or not
int isSpam(char* text)
{
    //Declare variables to store spam score and text length
    int spam_score = 0;
    int text_len = strlen(text);
    
    //Loop through the text
    for(int i=0; i<text_len; i++)
    {
        //If the character is uppercase
        if(ispunct(text[i])==0 && isupper(text[i]))
        {
            //Increment spam score
            spam_score++;
        }
        //If the character is lowercase
        else if(ispunct(text[i])==0 && islower(text[i]))
        {
            //Decrement spam score
            spam_score--;
        }
    }
    
    //Return the spam score
    return spam_score;
}

int main()
{
    //Read input text from the user
    char text[100];
    printf("Enter a text to check if it is spam or not: ");
    fgets(text, sizeof(text), stdin);
    
    //Check if the text is spam or not
    int spam_score = isSpam(text);
    
    //Print the result
    if(spam_score>=0)
    {
        printf("The text is not spam.\n");
    }
    else
    {
        printf("The text is spam.\n");
    }
    
    return 0;
}