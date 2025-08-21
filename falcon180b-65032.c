//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

struct keyword{
    char word[50];
    int freq;
};

struct sentence{
    char text[100];
};

struct theory{
    char name[50];
    char details[200];
};

void generate_theory(struct theory* t){
    char* keywords[]={"government","aliens","illuminati","chemtrails","9/11","moon landing","lizard people","flat earth","vaccines","covid-19"};
    int num_keywords=sizeof(keywords)/sizeof(keywords[0]);
    int keyword_index[num_keywords];
    int i;
    for(i=0;i<num_keywords;i++){
        keyword_index[i]=i;
    }
    for(i=0;i<num_keywords;i++){
        int j;
        for(j=i+1;j<num_keywords;j++){
            if(rand()%2){
                int temp=keyword_index[i];
                keyword_index[i]=keyword_index[j];
                keyword_index[j]=temp;
            }
        }
    }
    int num_keywords_in_theory=rand()%num_keywords+1;
    t->name[0]='\0';
    for(i=0;i<num_keywords_in_theory;i++){
        strcat(t->name,keywords[keyword_index[i]]);
        strcat(t->name," ");
    }
    t->details[0]='\0';
    for(i=0;i<num_keywords_in_theory;i++){
        strcat(t->details,keywords[keyword_index[i]]);
        strcat(t->details," ");
    }
    for(i=num_keywords_in_theory;i<3;i++){
        int keyword_index=rand()%num_keywords;
        strcat(t->details,keywords[keyword_index]);
        strcat(t->details," ");
    }
    strcat(t->details,". It's all connected.");
}

int main(){
    srand(time(NULL));
    struct theory t;
    generate_theory(&t);
    printf("Conspiracy theory: %s\n",t.name);
    printf("Details: %s\n",t.details);
    return 0;
}