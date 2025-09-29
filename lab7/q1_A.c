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
    int num;
    printf("Enter the number\n");
    scanf("%d",&num);
    sprintf(msg.txt,"%d",num);
    msg.type=1;
    msgid=msgget((key_t)1234,0666|IPC_CREAT);
    msgsnd(msgid,(void *)&msg,strlen(msg.txt),0);
    printf("Msg sent");
    return 0;
}

/*Process A wants to send a number to Process B. Once received, Process B has to check
whether the number is palindrome or not. Write a C program to implement this
interprocess communication using a message queue.*/