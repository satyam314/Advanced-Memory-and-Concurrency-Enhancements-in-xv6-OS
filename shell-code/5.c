#include <stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<string.h>
#include<sys/wait.h>

int main(int argc, char*argv[]){
	pid_t rc=fork();
	if(rc==0){
        // pid_t child=getpid();
		// printf("I am child: %d\n",child);
        
       
        
        printf("a\n");
		exit(0);
	}
	else if(rc>0){
		int p=waitpid(rc, NULL,0);
        char*args[3];
        printf("b\n");
        if(argc>3){
            printf("INvalid\n");
            exit(2);
        }
        args[0]=argv[1];
        args[1]=argv[2];
        args[2]=NULL;
        execvp(args[0],args);
        
		printf("I am parent of: %d\n",p);
		
	}
	else{
	exit(1);}
	return 0;
}