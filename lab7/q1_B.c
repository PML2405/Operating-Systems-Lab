#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>
#include<sys/msg.h>
#include<sys/ipc.h>

struct my_msg{
    long int type;
    char txt[256];
};

int main(){
    struct my_msg msg;
    int msgid;
    
    
    msgid=msgget((key_t)1234,0666|IPC_CREAT);
    
    msgrcv(msgid,(void *)&msg,255,1,0);
    char num[255];
    strcpy(num,msg.txt);
    int i=0;
    int n=strlen(num);
    while(i!=n/2){
        if (num[i]!=num[n-i-1]){
            printf("Num not palindrome");
            return 0;
        }
        i++;
    }
    printf("Number is palindrome");
    
    return 0;
}