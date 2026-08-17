#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    char message_buffer[15] = "Hello\n";
    char read_buffer[15];
    int fd[2];
    int rv = pipe(fd);
    if(rv < 0) {
        printf("Error creating pipe\n");
    }
    int pid = fork();
    if(pid < 0) {
        fprintf(stderr, "Error: fork failed\n"); 
    }
    else if(pid == 0) {
        close(fd[1]);
        read(fd[0], read_buffer, sizeof(read_buffer));
        close(fd[0]);
        printf("Child: %s", read_buffer);
    }
    else {
        close(fd[0]);
        write(fd[1], message_buffer, sizeof(message_buffer));
        close(fd[1]);
        int wstatus;
        wait(&wstatus);
    }
    return 0;
}