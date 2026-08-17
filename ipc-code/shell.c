#include  <stdio.h>
#include  <sys/types.h>
#include<sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include<signal.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64
int foreground_id=-1;
int background_pid[MAX_TOKEN_SIZE];
int fore_pgid=-1;

/* Splits the string by space and returns the array of tokens
*
*/
char **tokenize(char *line)
{
  char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
  char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
  int i, tokenIndex = 0, tokenNo = 0;

  for(i =0; i < strlen(line); i++){

    char readChar = line[i];

    if (readChar == ' ' || readChar == '\n' || readChar == '\t'){
      token[tokenIndex] = '\0';
      if (tokenIndex != 0){
	tokens[tokenNo] = (char*)malloc(MAX_TOKEN_SIZE*sizeof(char));
	strcpy(tokens[tokenNo++], token);
	tokenIndex = 0; 
      }
    } else {
      token[tokenIndex++] = readChar;
    }
  }
 
  free(token);
  tokens[tokenNo] = NULL ;
  return tokens;
}

void handle_sig(int sig){
	if(fore_pgid>0){
		kill(-fore_pgid,SIGINT);
		fore_pgid=-1;
		printf("\n");
	}
	//return;
}

int main(int argc, char* argv[]) {
	char  line[MAX_INPUT_SIZE];            
	char  **tokens;              
	int i;
	

	int background_index=0;
	while(1) {			
		/* BEGIN: TAKING INPUT */
		signal(SIGINT,handle_sig);
		bzero(line, sizeof(line));
		printf("$ ");
		scanf("%[^\n]", line);
		getchar();

		//printf("Command entered: %s (remove this debug output later)\n", line);
		/* END: TAKING INPUT */

		line[strlen(line)] = '\n'; //terminate with new line
		tokens = tokenize(line);
   
       //do whatever you want with the commands, here we just print them
		if(tokens[0]==NULL){
			continue;
		}
		char* oops="cd";
		char*oops1="&&";
		char* oops2="&";
		char* oops3="exit";
		char* po="|";
		if (strcmp(tokens[0], oops3) == 0) {
			// Kill foreground process group, if any
			printf("a");
			if (fore_pgid != -1) {
				kill(-fore_pgid, SIGTERM);
				printf("Process with PID %d killed.\n", fore_pgid);
				fore_pgid = -1;
			}

			// Kill all background processes
			for (int j = 0; j < background_index; j++) {
				if (background_pid[j] > 0) {
					kill(background_pid[j], SIGTERM);
					printf("Process with PID %d killed.\n", background_pid[j]);
				}
			}

			// Wait for all child processes to terminate
			pid_t pid;
			int status;
			while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
				printf("Process with PID %d reaped.\n", pid);
			}

			printf("Exiting shell.\n");
			break; // Exit the main loop
		}

	   
		if(strcmp(tokens[0], oops) == 0){
			// if(tokens.size()<2){
			// 	exit(1);
			// }
			int p=chdir(tokens[1]);
			continue;
		}
	   
	   	int rs=fork();
	   
	   	int p=0;
		while(tokens[p]!=NULL){
			p++;
		}
		p--;
		
		if(strcmp(tokens[p],oops2)==0){
			
			if(rs==0){
				setpgid(0, 0); 
				tokens[p]=NULL;
				execvp(tokens[0],tokens);
				//printf("\n");
				printf("Wrong command\n");
				exit(0);
			}
			else{
				int wstatus;
				printf("process pid is %d \n",rs);
				background_pid[background_index]=rs;
				background_index++;
			
				int pidss=waitpid(rs,&wstatus,WNOHANG);	
			}	
		}
	   else{
			int background=-1;
			if(rs==0){
				setpgid(0, 0);
				int numproc=1;
				int prev=0;
				
				for(int i=0;i<MAX_NUM_TOKENS;i++){
					if(tokens[i]==NULL){
						break;
					}
					if(strcmp(tokens[i],po)==0){
						int fd[2];
						int rv = pipe(fd);
						tokens[i]=NULL;
						i++;
						if(rv < 0) {
							printf("Error creating pipe\n");
						}
						int fork1=fork();
						if(fork1<0){
							fprintf(stderr, "Error: fork failed\n"); 
						}
						else if(fork1==0){
							close(fd[0]);
							dup2(fd[1],STDOUT_FILENO);
							close(fd[1]);
							execvp(tokens[0],tokens);
						}
						else{
							wait(NULL);
						}
						int fork2=fork();
						if(fork2<0){
							fprintf(stderr, "Error: fork failed\n"); 
						}
						else if(fork2==0){
							close(fd[1]);
							dup2(fd[0],STDIN_FILENO);
							close(fd[0]);
							execvp(tokens[i],tokens+i);
						}
						else{
							wait(NULL);
						}
						close(fd[1]);
						close(fd[0]);
						break;
			
					}
					if(!strcmp(tokens[i],oops1)){
						tokens[i]=NULL;
						if(fork()==0){
							setpgid(0,fore_pgid);
							execvp(*(tokens+prev),(tokens+prev));
							printf("Shell: Incorrect Command : %s\n",*(tokens+prev));
							exit(0);

						}
						else {
                            wait(NULL); // Since "&&" denotes sequential, we need to wait for the previous foreground process to get done
                            prev = i + 1; // Index updated
                        }
                        continue;
					}
					if (!strcmp(tokens[i], "&&&")) {
                        tokens[i] = NULL; // We replace "&&" with NULL, to help execvp, another way would be to create a separate char* argv[]
                        numproc ++ ; // Number of parallel processes increased by 1
                        if (fork() == 0) {
                            setpgid(0, fore_pgid); // If we get a SIGINT in between, we need to handle it correctly
                            execvp(*(tokens+prev), (tokens+prev)); // Execute the current command
                            printf("Shell: Incorrect Command : %s\n",*(tokens+prev));
							exit(0);
                        }
                        else {
                            // wait(null) not needed
                            prev = i + 1; // Index updated

                        }
                        continue;
                    }
				}
				if(fork()==0){
					setpgid(0,fore_pgid);
					execvp(*(tokens+prev),tokens+prev);
					printf("Shell: Incorrect Command : %s\n",tokens[0]);
					exit(0);
				}
				else {

					for(int i = 0 ; i < numproc ; i++){
						wait(NULL);
					}
					// Must have as many wait statements as the processes we created
					// For && we were reaping instantly, for &&& we incremented the counter
				}
				
				//printf("\n");
				// printf("Wrong command\n");
				 exit(0);
			}
			else{
				if (background == -1) {
                    fore_pgid = rs; // update value of fore_pgid (for SIGINT to work properly)
                    waitpid(rs, NULL, 0); // 
                }
				int wstatus;
				fore_pgid=-1;
				//int cdis=waitpid(rs,&wstatus,0);
			}
	   }


		// for(i=0;tokens[i]!=NULL;i++){
		// 	printf("found token %s (remove this debug output later)\n", tokens[i]);
		// }
		pid_t pid;
		int status;
		while ((pid=waitpid(-1,&status,WNOHANG))>0)
		{
			printf("Process with pid %d ended",pid);
		}
		
       
		// Freeing the allocated memory	
		for(i=0;tokens[i]!=NULL;i++){
			free(tokens[i]);
		}
		free(tokens);

	}
	return 0;
}
