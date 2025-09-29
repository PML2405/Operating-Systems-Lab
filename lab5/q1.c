/*Write a C program to block a parent process until  the child completes using  a wait 
system call. */
#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<stdlib.h>
#include<errno.h>

int main(){
    pid_t pid;

    pid=fork();
    if(pid<0){
        perror("Fork failed");
        exit(1);
    }
    else if(pid==0){
        printf("Child process with pid %d is created\n",getpid());
        sleep(5);
        printf("Child process with pid %d is completed\n",getpid());
        exit(0);
    }
    else{
        printf("Parent process with pid %d is waiting for child process to complete\n",getpid());
        wait(NULL);
        printf("Child process completed, parent process with pid %d resumes\n",getpid());
    }
}