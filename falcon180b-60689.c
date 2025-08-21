//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: complex
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 1000

typedef struct{
    char title[100];
    char author[100];
    char content[MAX_SIZE];
    int pages;
    int currentPage;
}Book;

typedef struct{
    Book books[100];
    int numBooks;
}Library;

Library initializeLibrary(){
    Library lib;
    lib.numBooks = 0;
    return lib;
}

void addBook(Library* lib, char* title, char* author, char* content, int pages){
    Book* newBook = (Book*)malloc(sizeof(Book));
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    strcpy(newBook->content, content);
    newBook->pages = pages;
    newBook->currentPage = 1;
    lib->books[lib->numBooks] = *newBook;
    lib->numBooks++;
}

void displayBooks(Library lib){
    int i;
    for(i=0;i<lib.numBooks;i++){
        printf("\nBook Title: %s\nAuthor: %s\nPages: %d\n", lib.books[i].title, lib.books[i].author, lib.books[i].pages);
    }
}

void readBook(Library* lib, int index){
    Book* currentBook = &(lib->books[index]);
    char content[MAX_SIZE];
    strcpy(content, currentBook->content);
    int pages = currentBook->pages;
    int i,j;
    for(i=0;i<pages;i++){
        printf("\nPage %d:\n", i+1);
        for(j=0;j<MAX_SIZE;j++){
            if(content[j]!= '\0'){
                printf("%c", content[j]);
            }else{
                break;
            }
        }
        printf("\n");
    }
}

int main(){
    Library lib = initializeLibrary();
    char title[100], author[100], content[MAX_SIZE];
    int pages;
    printf("\nEnter book title: ");
    scanf("%s", title);
    printf("\nEnter book author: ");
    scanf("%s", author);
    printf("\nEnter book content:\n");
    scanf("%[^\n]s", content);
    pages = strlen(content)/(MAX_SIZE-1)+1;
    addBook(&lib, title, author, content, pages);
    displayBooks(lib);
    printf("\nEnter book index to read: ");
    int index;
    scanf("%d", &index);
    readBook(&lib, index);
    return 0;
}