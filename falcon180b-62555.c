//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: retro
#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct{
    char text[MAX_FORTUNE_LENGTH];
}Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void load_fortunes(){
    FILE* file;
    char line[MAX_FORTUNE_LENGTH];
    char* token;
    int i=0;

    file=fopen("fortunes.txt","r");

    if(file==NULL){
        printf("Error loading fortunes\n");
        exit(1);
    }

    while(fgets(line,MAX_FORTUNE_LENGTH,file)!=NULL){
        fortunes[i].text[0]='\0';
        token=strtok(line,"\n");
        while(token!=NULL){
            strcat(fortunes[i].text,token);
            token=strtok(NULL,"\n");
        }
        i++;
    }

    num_fortunes=i;

    fclose(file);
}

void print_fortune(int index){
    printf("%s\n",fortunes[index].text);
}

int main(){
    srand(time(NULL));

    load_fortunes();

    printf("Welcome to the Automated Fortune Teller\n");
    printf("What is your name? ");
    scanf("%s",fortunes[0].text);

    print_fortune(0);

    printf("Your fortune is:\n");
    print_fortune(rand()%num_fortunes);

    return 0;
}