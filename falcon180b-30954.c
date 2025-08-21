//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: intelligent
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

struct Movie{
    char title[50];
    int year;
    char director[50];
    char cast[100];
    char genre[20];
    int runtime;
    int rating;
};

int main(){
    int n,i,j,k,l,m,count=0;
    printf("Enter the number of movies: ");
    scanf("%d",&n);
    struct Movie movies[n];
    for(i=0;i<n;i++){
        printf("\nEnter movie %d details:\n",i+1);
        printf("Title: ");
        scanf("%s",movies[i].title);
        movies[i].title[strcspn(movies[i].title,"\n")] = '\0';
        printf("Year: ");
        scanf("%d",&movies[i].year);
        printf("Director: ");
        scanf("%s",movies[i].director);
        movies[i].director[strcspn(movies[i].director,"\n")] = '\0';
        printf("Cast: ");
        scanf("%s",movies[i].cast);
        movies[i].cast[strcspn(movies[i].cast,"\n")] = '\0';
        printf("Genre: ");
        scanf("%s",movies[i].genre);
        movies[i].genre[strcspn(movies[i].genre,"\n")] = '\0';
        printf("Runtime: ");
        scanf("%d",&movies[i].runtime);
        printf("Rating: ");
        scanf("%d",&movies[i].rating);
    }
    printf("\nList of movies:\n");
    for(i=0;i<n;i++){
        printf("\n%d. %s (%d) - Director: %s - Cast: %s - Genre: %s - Runtime: %d minutes - Rating: %d\n",i+1,movies[i].title,movies[i].year,movies[i].director,movies[i].cast,movies[i].genre,movies[i].runtime,movies[i].rating);
    }
    printf("\nEnter the name of the movie to search: ");
    scanf("%s",movies[0].title);
    for(i=0;i<n;i++){
        if(strcmp(movies[i].title,movies[0].title)==0){
            count++;
            printf("\n%d. %s (%d) - Director: %s - Cast: %s - Genre: %s - Runtime: %d minutes - Rating: %d\n",i+1,movies[i].title,movies[i].year,movies[i].director,movies[i].cast,movies[i].genre,movies[i].runtime,movies[i].rating);
        }
    }
    if(count==0){
        printf("\nMovie not found!");
    }
    return 0;
}