//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include<stdio.h>
#include<ctype.h>
#include<string.h>

int main()
{
    char pass[50],*p,*d,*a,*s,*n;
    int len,i,c=0,l=0,u=0,d1=0,d2=0,s1=0,s2=0,p1=0,p2=0,p3=0,p4=0,p5=0,p6=0;
    printf("Enter Password: ");
    gets(pass);
    len=strlen(pass);
    for(i=0;i<len;i++)
    {
        if(isalpha(pass[i]))
            c++;
        if(isdigit(pass[i]))
            d++;
        if(isspace(pass[i]))
            s++;
        if(pass[i]=='!')
            p1++;
        if(pass[i]=='@')
            p2++;
        if(pass[i]=='#')
            p3++;
        if(pass[i]=='$')
            p4++;
        if(pass[i]=='%')
            p5++;
        if(pass[i]=='&')
            p6++;
    }
    p=pass;
    d=strchr(pass,'1');
    a=strchr(pass,'2');
    s=strchr(pass,'3');
    n=strchr(pass,'4');
    if(c>0 && d>0 && a>0 && s>0 && n>0)
        l=1;
    if(len>=8)
        u=1;
    if(c>=1 && d>=1 && a>=1 && s>=1 && n>=1)
        p1=1;
    if(c>=2 && d>=2 && a>=2 && s>=2 && n>=2)
        p2=1;
    if(c>=3 && d>=3 && a>=3 && s>=3 && n>=3)
        p3=1;
    if(c>=4 && d>=4 && a>=4 && s>=4 && n>=4)
        p4=1;
    if(c>=5 && d>=5 && a>=5 && s>=5 && n>=5)
        p5=1;
    if(c>=6 && d>=6 && a>=6 && s>=6 && n>=6)
        p6=1;
    if(l==1 && u==1 && p1==1 && p2==1 && p3==1 && p4==1 && p5==1 && p6==1)
        printf("Password is Strong");
    else
        printf("Password is Weak");
    return 0;
}