/*Create a zombie (defunct) child process (a child with exit() call, but no corresponding
wait() in the sleeping parent) and allow the init process to adopt it (after parent
terminates). Run the process as a background process and run the “ps” command.*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t child_pid = fork();

    // Parent process
    if (child_pid > 0) {
        printf("Parent (PID: %d) is exiting now.\n", getpid());
        // Parent exits immediately, orphaning the running child.
    }
    // Child process
    else if (child_pid == 0) {
        printf("Child (PID: %d) started. My parent's PID is %d.\n", getpid(), getppid());
        
        // Sleep for a few seconds to give the parent time to exit
        sleep(2);
        
        printf("Child (PID: %d) is still running.\n", getpid());
        printf("My parent has exited. My new parent's PID is now: %d\n", getppid());
        
        // Sleep a bit more to allow 'ps' check
        sleep(5);
        printf("Child is now finishing.\n");
    }
    // Fork failed
    else {
        perror("fork failed");
        return 1;
    }

    return 0;
}
