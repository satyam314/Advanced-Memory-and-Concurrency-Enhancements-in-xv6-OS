#include <stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
int main(int argc, char*argv[]){
	int rc=fork();
	if(rc==0){
		printf("I am child\n");
		exit(0);
	}
	else if(rc>0){
		int p=wait(NULL);
		printf("I am parent\n");
		
	}
	else{
	exit(1);}
	return 0;
}
