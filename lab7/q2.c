/*Implement a parent process, which sends an English alphabet to a child process
using shared memory. The child process responds with the next English alphabet
to the parent. The parent displays the reply from the Child.*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>
#include<sys/shm.h>
#include<sys/ipc.h>
#include<sys/wait.h>
struct sh_mem{
    int turn;
    char a;
};

int main(){
    int shmid;
    struct sh_mem *s;  
    shmid=shmget((key_t)1234,sizeof(struct sh_mem),0666|IPC_CREAT);
    s=(struct sh_mem *)shmat(shmid,(void*)0,0);  
    s->turn=0;  
    
    printf("I'm the parent\n");  // Move this before fork
    printf("Enter char:");
    scanf(" %c",&s->a);  // Get input before fork
    s->turn=1;  // Signal child that data is ready
    
    pid_t pid=fork();
    if(pid==0){
        printf("Inside child process\n");
        while(s->turn!=1){  
            sleep(1);  
        }
        if(s->turn==1){  
            if(s->a=='z' || s->a=='Z'){  
                s->a=s->a=='z'?'a':'A';  
            }else{
                s->a+=1;  
            }
            s->turn=2;  
        }
        exit(0);
    }else{
        while(s->turn!=2) sleep(1);  
        wait(NULL);
        printf("Char from child %c\n",s->a);  
        
        // Cleanup
        shmdt(s);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}