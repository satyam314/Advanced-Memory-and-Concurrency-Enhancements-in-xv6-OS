#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    int rc = fork();
    if(rc < 0) {    // fork failed, exit karo
        fprintf(stderr, "fork failed\n");
        exit(1);
    }
    else if(rc == 0) {  // child process
        printf("I am child (pid:%d)\n", (int) getpid());
        sleep(100);
        printf("Child process finished\n");
        // exit(0);
    }
    else {  //parent process
        // int wc = wait(NULL);
        sleep(5);
        printf("Killing child with PID: %d\n", rc);
        kill(rc, SIGKILL);
        int status;
        int wc = waitpid(rc, &status, 0);
        if (WIFSIGNALED(status)) {
            printf("Child killed by signal %d\n", WTERMSIG(status));
        }
        printf("I am parent of %d (wc:%d) (pid:%d)\n", rc, wc, (int) getpid());
    }
    return 0;
}