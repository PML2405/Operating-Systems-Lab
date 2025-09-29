/*Write a program to create a child process. Display the process IDs of the process,
parent and child (if any) in both the parent and child processes.*/
#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<unistd.h>

int main(){
    pid_t pid;
    pid=fork();
    if (pid<0){
        perror("Fork failed");
        exit(0);
    } else if (pid==0){
        pid_t ppid=getppid();
        printf("This is child process %d, parent is %d\n",getpid(),ppid);
        exit(0);
    }else{
        printf("This is parent %d executing, child is %d\n",getpid(),pid);
        exit(0);
    }
}