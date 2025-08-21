//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

char *key="Encrypt this";
char *enc_buf="5234374b616d34783b2e693a6d6178317861623450266e6f766f7454656b6d6f56563836303a3f633f7876253462683e2b21652f57296b756f6f2a276337637b33297779677a617877726b29727a71213825676676633f6b26716b77297f27396c286c2b6a7d677d7e3f";
char *dec_buf="4d657373616765207769746820416d656e";

void crypt(char *buf,char mode)
{
int i=0,j=0,k=0,l=0,m=0;
char xor=0;

if(mode=='e')
{
if(!buf)buf=enc_buf;

l=strlen(buf);
m=strlen(key);
for(i=0,j=0;j<l;j++)
{
if(i>=(m-1))i=0;
xor=buf[j]^key[i++];
buf[j]=(xor%128)+32;
}
}
else if(mode=='d')
{
if(!buf)buf=dec_buf;

l=strlen(buf);
m=strlen(key);
for(i=0,j=0;j<l;j++)
{
if(i>=(m-1))i=0;
xor=buf[j]-32;
buf[j]=xor^key[i++];
}
}

}

void main()
{
char buf[1024]={0};

strcpy(buf,enc_buf);
crypt(buf,'d');
printf("%s\n",buf);

strcpy(buf,dec_buf);
crypt(buf,'e');
printf("%s\n",buf);

}