//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: portable
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

// Node structure for the linked list
struct node{
    char word[100];
    int freq;
    struct node* next;
};

// Function to add a word to the linked list
void add_word(struct node** head, char* word){
    struct node* new_node = (struct node*)malloc(sizeof(struct node));
    strcpy(new_node->word, word);
    new_node->freq = 1;
    new_node->next = *head;
    *head = new_node;
}

// Function to print the linked list
void print_list(struct node* head){
    while(head!= NULL){
        printf("%s %d\n", head->word, head->freq);
        head = head->next;
    }
}

// Function to compare two strings ignoring case
int compare(char* str1, char* str2){
    int i = 0;
    while(str1[i]!= '\0' && str2[i]!= '\0'){
        if(tolower(str1[i])!= tolower(str2[i])){
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to count the frequency of words in a string
void count_words(char* str, struct node** head){
    char* word = strtok(str, ",.?!;:");
    while(word!= NULL){
        struct node* curr_node = *head;
        while(curr_node!= NULL){
            if(compare(word, curr_node->word)){
                curr_node->freq++;
                break;
            }
            curr_node = curr_node->next;
        }
        if(curr_node == NULL){
            add_word(head, word);
        }
        word = strtok(NULL, ",.?!;:");
    }
}

// Main function
int main(){
    char input[10000];
    struct node* head = NULL;

    // Taking input from the user
    printf("Enter the text: ");
    fgets(input, 10000, stdin);

    // Removing newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Counting the frequency of words
    count_words(input, &head);

    // Printing the frequency of words
    printf("Word Frequency:\n");
    print_list(head);

    return 0;
}