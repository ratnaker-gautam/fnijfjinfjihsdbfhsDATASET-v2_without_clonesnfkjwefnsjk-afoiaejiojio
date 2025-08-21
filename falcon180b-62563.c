//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX_WORDS 1000 //maximum number of words that can be stored
#define MAX_CHARS 50 //maximum number of characters in a word

char words[MAX_WORDS][MAX_CHARS]; //array to store words
int num_words; //number of words in the array

void read_file(FILE* fp)
{
    char ch = fgetc(fp); //read first character
    while(ch!= EOF) //loop until end of file is reached
    {
        if(isalpha(ch)) //if character is a letter
        {
            int i = 0; //initialize counter
            while(isalpha(ch) && i < MAX_CHARS) //loop until end of word is reached or maximum length is reached
            {
                words[num_words][i] = tolower(ch); //convert to lowercase and store in array
                ch = fgetc(fp); //read next character
                i++;
            }
            words[num_words][i] = '\0'; //add null terminator
            num_words++; //increment number of words
        }
        else //if character is not a letter
        {
            ch = fgetc(fp); //read next character
        }
    }
}

void display_words()
{
    int i;
    for(i = 0; i < num_words; i++)
    {
        printf("%s ", words[i]); //print each word
    }
}

int main()
{
    FILE* fp;
    fp = fopen("romance.txt", "r"); //open file for reading
    if(fp == NULL) //check if file was successfully opened
    {
        printf("Error opening file\n");
        exit(1);
    }
    read_file(fp); //read words from file
    fclose(fp); //close file
    display_words(); //display words
    return 0;
}