//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

//This program demonstrates how to perform sentiment analysis on a given text.
int main() {
    //Declare a string variable to hold the text
    char text[100];

    //Prompt the user to enter the text
    printf("Enter the text for sentiment analysis: ");
    fgets(text, sizeof(text), stdin);

    //Convert the string to lowercase for uniformity
    for(int i = 0; text[i]!= '\0'; i++)
        text[i] = tolower(text[i]);

    //Calculate the sentiment score
    float score = 0;
    for(int i = 0; text[i]!= '\0'; i++) {
        if(text[i] == '!')
            score += -1;
        else if(text[i] == '.')
            score += 0;
        else if(text[i] == '?')
            score += 0;
        else if(text[i] == ':')
            score += 0;
        else if(text[i] == ',')
            score += 0;
        else if(text[i] == ';')
            score += 0;
        else if(text[i] == '(')
            score += 0;
        else if(text[i] == ')')
            score += 0;
        else if(text[i] == '*')
            score += 0;
        else if(text[i] == '\"')
            score += 0;
        else if(text[i] == '|')
            score += 0;
        else if(text[i] == '-')
            score += 0;
        else if(text[i] == '+')
            score += 0;
        else if(text[i] == '/')
            score += 0;
        else if(text[i] == '=')
            score += 0;
        else if(text[i] == '[')
            score += 0;
        else if(text[i] == ']')
            score += 0;
        else if(text[i] == '{')
            score += 0;
        else if(text[i] == '}')
            score += 0;
        else if(text[i] == '<')
            score += 0;
        else if(text[i] == '>')
            score += 0;
        else if(text[i] == '&')
            score += 0;
        else if(text[i] == '\\')
            score += 0;
        else if(text[i] == '@')
            score += 0;
        else if(text[i] == '!')
            score += -1;
        else if(text[i] == '\"')
            score += -1;
        else if(text[i] == '(')
            score += -1;
        else if(text[i] == ')')
            score += -1;
        else if(text[i] == '{')
            score += -1;
        else if(text[i] == '}')
            score += -1;
        else if(text[i] == '<')
            score += -1;
        else if(text[i] == '>')
            score += -1;
        else if(text[i] == '&')
            score += -1;
        else if(text[i] == '\\')
            score += -1;
        else if(text[i] == '@')
            score += -1;
        else if(text[i] == '-')
            score += -1;
        else if(text[i] == '+')
            score += -1;
        else if(text[i] == '/')
            score += -1;
        else if(text[i] == '=')
            score += -1;
        else if(text[i] == '[')
            score += -1;
        else if(text[i] == ']')
            score += -1;
        else if(text[i] == '{')
            score += -1;
        else if(text[i] == '}')
            score += -1;
        else if(text[i] == '<')
            score += -1;
        else if(text[i] == '>')
            score += -1;
        else if(text[i] == '&')
            score += -1;
        else if(text[i] == '\\')
            score += -1;
        else if(text[i] == '@')
            score += -1;
        else if(text[i] == '!')
            score += 1;
        else if(text[i] == '\"')
            score += 1;
        else if(text[i] == '(')
            score += 1;
        else if(text[i] == ')')
            score += 1;
        else if(text[i] == '{')
            score += 1;
        else if(text[i] == '}')
            score += 1;
        else if(text[i] == '<')
            score += 1;
        else if(text[i] == '>')
            score += 1;
        else if(text[i] == '&')
            score += 1;
        else if(text[i] == '\\')
            score += 1;
        else if(text[i] == '@')
            score += 1;
        else if(text[i] == '-')
            score += 1;
        else if(text[i] == '+')
            score += 1;
        else if(text[i] == '/')
            score += 1;
        else if(text[i] == '=')
            score += 1;
        else if(text[i] == '[')
            score += 1;
        else if(text[i] == ']')
            score += 1;
        else if(text[i] == '{')
            score += 1;
        else if(text[i] == '}')
            score += 1;
        else if(text[i] == '<')
            score += 1;
        else if(text[i] == '>')
            score += 1;
        else if(text[i] == '&')
            score += 1;
        else if(text[i] == '\\')
            score += 1;
        else if(text[i] == '@')
            score += 1;
    }

    //Print the sentiment score
    printf("The sentiment score of the text is: %.2f\n", score);

    return 0;
}