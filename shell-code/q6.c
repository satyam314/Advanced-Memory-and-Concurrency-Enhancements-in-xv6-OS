#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    int n = 4;
    for(int i = 0; i < n; i++) {
        int rc = fork();
        if(rc < 0) {    // fork failed, exit karo
            fprintf(stderr, "fork failed\n");
            exit(1);
        }
        else if(rc == 0) {  // child process
            //t++;
            printf("I am child (pid:%d) \n", (int) getpid());
            // exit(1);
        }
        else {  //parent process
            int wstatus;
            int wc = wait(&wstatus);
            // int wc = waitpid(-1, NULL, 0);
            printf("I am parent of %d (wc:%d) (pid:%d)\n", rc, wc, (int) getpid());
        }
    }
    return 0;
}