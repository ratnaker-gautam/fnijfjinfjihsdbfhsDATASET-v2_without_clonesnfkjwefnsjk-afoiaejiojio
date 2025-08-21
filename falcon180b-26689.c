//Falcon-180B DATASET v1.0 Category: Music Library Management System ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// Structure for a song
typedef struct song
{
    char name[50];
    char artist[50];
    char genre[50];
    char album[100];
    int duration;
    int year;
}song;

// Structure for a playlist
typedef struct playlist
{
    char name[50];
    int size;
    int capacity;
    song songs[100];
}playlist;

// Function to add a song to the playlist
void addSong(playlist* p, song s)
{
    int i;
    for(i=0;i<p->size;i++)
    {
        if(strcmp(s.name,p->songs[i].name)==0)
        {
            printf("Song already exists in the playlist.\n");
            return;
        }
    }
    if(p->size==p->capacity)
    {
        printf("Playlist is full.\n");
        return;
    }
    strcpy(p->songs[p->size].name,s.name);
    strcpy(p->songs[p->size].artist,s.artist);
    strcpy(p->songs[p->size].genre,s.genre);
    strcpy(p->songs[p->size].album,s.album);
    p->songs[p->size].duration=s.duration;
    p->songs[p->size].year=s.year;
    p->size++;
}

// Function to display the playlist
void displayPlaylist(playlist p)
{
    int i;
    printf("Playlist:\n");
    for(i=0;i<p.size;i++)
    {
        printf("%d. %s - %s\n",i+1,p.songs[i].name,p.songs[i].artist);
    }
}

// Function to search for a song in the playlist
void searchSong(playlist p, char* name)
{
    int i;
    for(i=0;i<p.size;i++)
    {
        if(strcmp(p.songs[i].name,name)==0)
        {
            printf("Song found at position %d.\n",i+1);
            return;
        }
    }
    printf("Song not found in the playlist.\n");
}

// Function to sort the playlist by song name
void sortPlaylist(playlist* p)
{
    int i,j;
    song temp;
    for(i=0;i<p->size-1;i++)
    {
        for(j=i+1;j<p->size;j++)
        {
            if(strcmp(p->songs[i].name,p->songs[j].name)>0)
            {
                temp=p->songs[i];
                p->songs[i]=p->songs[j];
                p->songs[j]=temp;
            }
        }
    }
}

int main()
{
    playlist p;
    strcpy(p.name,"My Playlist");
    p.size=0;
    p.capacity=100;

    song s1;
    strcpy(s1.name,"Shape of You");
    strcpy(s1.artist,"Ed Sheeran");
    strcpy(s1.genre,"Pop");
    strcpy(s1.album,"Divide");
    s1.duration=320;
    s1.year=2017;

    song s2;
    strcpy(s2.name,"Blinding Lights");
    strcpy(s2.artist,"The Weeknd");
    strcpy(s2.genre,"Synth-pop");
    strcpy(s2.album,"After Hours");
    s2.duration=200;
    s2.year=2020;

    addSong(&p,s1);
    addSong(&p,s2);

    displayPlaylist(p);

    searchSong(p,"Shape of You");

    sortPlaylist(&p);

    displayPlaylist(p);

    return 0;
}