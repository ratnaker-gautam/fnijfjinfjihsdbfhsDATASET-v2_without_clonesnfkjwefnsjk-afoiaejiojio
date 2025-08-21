//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: automated
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SEQUENCE_LENGTH 1000000 //maximum length of the sequence
#define MAX_READ_LENGTH 100 //maximum length of each read

//global variables
char sequence[MAX_SEQUENCE_LENGTH]; //the sequence to be sequenced
int sequence_length; //the length of the sequence
int read_length; //the length of each read
int num_reads; //the number of reads to be generated
int overlap_length; //the length of overlap between adjacent reads
char *reads[MAX_SEQUENCE_LENGTH]; //the array of reads generated

//function to generate random sequence
void generate_sequence(int length)
{
    char *bases = "ACGT";
    for(int i=0; i<length; i++)
    {
        sequence[i] = bases[rand()%4];
    }
    sequence_length = length;
}

//function to generate reads
void generate_reads()
{
    read_length = rand()%MAX_READ_LENGTH + 1; //randomly choose the length of each read
    overlap_length = rand()%MAX_READ_LENGTH; //randomly choose the length of overlap between adjacent reads
    num_reads = (sequence_length - read_length)/read_length + 1; //calculate the number of reads needed to cover the entire sequence
    int i, j;
    for(i=0; i<num_reads; i++)
    {
        reads[i] = (char*)malloc(read_length*sizeof(char));
        for(j=0; j<read_length; j++)
        {
            reads[i][j] = sequence[i*read_length + j];
        }
    }
}

//function to print the sequence
void print_sequence()
{
    printf("Sequence:\n");
    for(int i=0; i<sequence_length; i++)
    {
        printf("%c", sequence[i]);
    }
    printf("\n");
}

//function to print the reads
void print_reads()
{
    printf("Reads:\n");
    for(int i=0; i<num_reads; i++)
    {
        printf("Read %d:\n", i+1);
        for(int j=0; j<read_length; j++)
        {
            printf("%c", reads[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    srand(time(NULL)); //initialize random number generator
    generate_sequence(MAX_SEQUENCE_LENGTH); //generate the sequence
    generate_reads(); //generate the reads
    print_sequence(); //print the sequence
    print_reads(); //print the reads
    return 0;
}