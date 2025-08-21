//Falcon-180B DATASET v1.0 Category: Encryption ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>

#define SIZE 100
#define KEY 101

void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}

void generate_key(int key[],int size){
    int i;
    for(i=0;i<size;i++){
        key[i]=rand()%256;
    }
}

void encrypt(int key[],int size,int *message){
    int i,j;
    for(i=0;i<size;i++){
        j=i;
        while(j<size){
            swap(&message[i],&message[j]);
            j++;
        }
    }
    for(i=0;i<size;i++){
        message[i]=(message[i]+key[i])%256;
    }
}

void decrypt(int key[],int size,int *message){
    int i,j;
    for(i=0;i<size;i++){
        j=i;
        while(j<size){
            swap(&message[i],&message[j]);
            j++;
        }
    }
    for(i=0;i<size;i++){
        message[i]=(message[i]-key[i]+256)%256;
    }
}

int main(){
    int i,j,key[SIZE],message[SIZE],choice;
    char *string="This is a secret message";
    int string_length=strlen(string);
    int message_length=0;
    srand(time(NULL));
    generate_key(key,SIZE);
    for(i=0;i<string_length;i++){
        if(isalpha(string[i])){
            message[message_length++]=string[i];
        }
    }
    for(i=message_length;i<SIZE;i++){
        message[i]=' ';
    }
    printf("\nEnter 1 to encrypt and 2 to decrypt\n");
    scanf("%d",&choice);
    if(choice==1){
        encrypt(key,SIZE,message);
        printf("\nEncrypted message is:\n");
        for(i=0;i<SIZE;i++){
            printf("%c",message[i]);
        }
    }
    else if(choice==2){
        decrypt(key,SIZE,message);
        printf("\nDecrypted message is:\n");
        for(i=0;i<SIZE;i++){
            if(message[i]==' '){
                break;
            }
            printf("%c",message[i]);
        }
    }
    else{
        printf("\nInvalid choice");
    }
    return 0;
}