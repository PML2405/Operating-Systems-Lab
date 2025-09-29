/*Write a C program to load the binary executable of the previous program in a child 
process using the exec system call. */
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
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
        char *args[]={"./q1",NULL};
        execv(args[0],args);
        perror("Exec failed");
        exit(1);
    }
    else{
        printf("Parent process with pid %d is waiting for child process to complete\n",getpid());
        wait(NULL);
        printf("Child process completed, parent process with pid %d resumes\n",getpid());
    }
}