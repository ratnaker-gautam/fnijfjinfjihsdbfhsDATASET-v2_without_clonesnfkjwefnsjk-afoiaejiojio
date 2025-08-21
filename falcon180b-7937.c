//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_t{
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(){
    FILE* fp;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    struct word_t words[MAX_WORDS];
    int num_words=0;
    int i;

    //initialize all words to zero
    for(i=0;i<MAX_WORDS;i++){
        words[i].count=0;
    }

    //open the input file
    fp=fopen("input.txt","r");
    if(fp==NULL){
        printf("Error: could not open input file\n");
        return 1;
    }

    //read the input file and count the frequency of each word
    while(fgets(line,1024,fp)!=NULL){
        char* token=strtok(line,",.!?;:");
        while(token!=NULL){
            if(strlen(token)>MAX_WORD_LENGTH){
                printf("Error: word is too long\n");
                return 1;
            }
            strcpy(word,token);
            for(i=0;i<strlen(word);i++){
                word[i]=tolower(word[i]);
            }
            if(num_words>=MAX_WORDS){
                printf("Error: too many words\n");
                return 1;
            }
            int j;
            for(j=0;j<num_words;j++){
                if(strcmp(words[j].word,word)==0){
                    words[j].count++;
                    break;
                }
            }
            if(j==num_words){
                strcpy(words[num_words].word,word);
                words[num_words].count=1;
                num_words++;
            }
            token=strtok(NULL,",.!?;:");
        }
    }

    //close the input file
    fclose(fp);

    //open the output file
    fp=fopen("output.txt","w");
    if(fp==NULL){
        printf("Error: could not open output file\n");
        return 1;
    }

    //write the spam detection results to the output file
    for(i=0;i<num_words;i++){
        if(words[i].count>0){
            fprintf(fp,"%s %d\n",words[i].word,words[i].count);
        }
    }

    //close the output file
    fclose(fp);

    return 0;
}