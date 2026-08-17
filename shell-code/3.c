#include <stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<string.h>
#include<sys/wait.h>

int main(int argc, char*argv[]){
	pid_t rc=fork();
	if(rc==0){
        pid_t child=getpid();
		printf("I am child: %d\n",child);
        char*myargs[3];
        myargs[0]=strdup("ls");
        myargs[1]=strdup("-l");
        myargs[2]=NULL;
        execvp(myargs[0],myargs);
        printf("a\n");
		exit(0);
	}
	else if(rc>0){
		int p=waitpid(rc, NULL,0);
		printf("I am parent of: %d\n",p);
		
	}
	else{
	exit(1);}
	return 0;
}