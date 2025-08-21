//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 100
#define MAX_LENGTH 20

char words[MAX_WORDS][MAX_LENGTH];
int numWords = 0;

void addWord(char* word)
{
    strcpy(words[numWords], word);
    numWords++;
}

void generateConspiracy()
{
    srand(time(NULL));
    char noun1[MAX_LENGTH];
    char noun2[MAX_LENGTH];
    char verb[MAX_LENGTH];
    char article[MAX_LENGTH];
    char preposition[MAX_LENGTH];
    char adjective[MAX_LENGTH];
    char adverb[MAX_LENGTH];
    char conjunction[MAX_LENGTH];
    
    strcpy(noun1, words[rand() % numWords]);
    strcpy(noun2, words[rand() % numWords]);
    strcpy(verb, words[rand() % numWords]);
    strcpy(article, words[rand() % numWords]);
    strcpy(preposition, words[rand() % numWords]);
    strcpy(adjective, words[rand() % numWords]);
    strcpy(adverb, words[rand() % numWords]);
    strcpy(conjunction, words[rand() % numWords]);
    
    printf("The %s %s is %s by the %s using %s %s and %s %s.\n", article, noun1, verb, noun2, adjective, adverb, conjunction, preposition);
}

int main()
{
    addWord("government");
    addWord("illuminati");
    addWord("aliens");
    addWord("chemtrails");
    addWord("vaccines");
    addWord("9/11");
    addWord("moon landing");
    addWord("flat earth");
    addWord("lizard people");
    addWord("secret societies");
    
    int choice;
    do
    {
        printf("Enter 1 to add a word or any other key to generate a conspiracy theory:\n");
        scanf("%d", &choice);
        
        if(choice == 1)
        {
            char word[MAX_LENGTH];
            printf("Enter the word:\n");
            scanf("%s", word);
            addWord(word);
        }
        else
        {
            generateConspiracy();
        }
        
        printf("\nPress any key to continue...\n");
        getchar();
    }while(1);
    
    return 0;
}