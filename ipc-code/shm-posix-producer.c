/**
 * Simple program demonstrating shared memory in POSIX systems.
 *
 * This is the producer process that writes to the shared memory region.
 *
 * Figure 3.17
 *
 * @author Silberschatz, Galvin, and Gagne
 * Operating System Concepts  - Ninth Edition
 * Copyright John Wiley & Sons - 2013
 */

 #include <unistd.h>
 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include <fcntl.h>
 #include <sys/shm.h>
 #include <sys/stat.h>
 #include <sys/mman.h>
 #include <sys/msg.h>
#include <string.h>

#define MAX_SIZE 20
#define fifo_w "/tmp/prod"	// for communicating that message that message produced
#define fifo_r "/tmp/cons" 

 int main()
 {
     const int SIZE = 4096;
     const int NUM_MSGS = 1000;
	const char *name = "OS PART sat";
	const char *free_message= "freeeee";
	const char *true_message= "OSisFUN";
 
     int shm_fd;
     void *ptr;
 
     /* create the shared memory segment */
     shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
     printf("%d",shm_fd);
     if(shm_fd==-1){
        printf("Failed\n");
        exit(-1);
     }
 
     /* configure the size of the shared memory segment */
     ftruncate(shm_fd,SIZE);
 
     /* now map the shared memory segment in the address space of the process */
     ptr = mmap(0,SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
     if (ptr == MAP_FAILED) {
         printf("Map failed\n");
         return -1;
     }
 
     /**
      * Now write to the shared memory region.
       *
      * Note we must increment the value of ptr after each write.
      */
    //const char*newmessage="freeeee";
	for(int i=0;i<512;i++){
		memcpy(ptr + 8*i, free_message, strlen(free_message)+1);
	}

    mkfifo(fifo_w, 0666);
	mkfifo(fifo_r, 0666);
	int fd_w = open(fifo_w, O_WRONLY);
	int fd_r = open(fifo_r, O_RDONLY);


    int index;
	char free_slot[8];

	int i = 0;
    
    for(;i<SIZE/8;i++){
        index=i*8;
        strncpy(free_slot,ptr+index,8);
        printf("base free %d - %s\n",i+1,free_slot);
        memcpy(ptr+index,true_message,strlen(true_message)+1);
        write(fd_w, &index, sizeof(index));
    }

    for (; i < NUM_MSGS; i++) {

		read(fd_r, &index, sizeof(index));
		strncpy(free_slot, ptr + index, 8);
		printf("index %d, %d - %s\n", index, i+1, free_slot);
		memcpy(ptr + index, true_message, strlen(true_message)+1);
		write(fd_w, &index, sizeof(index));
	}
    //printf("%d",strlen(true_message));
    while (1)
    {
        /* code */
        read(fd_r,&index,sizeof(index));
        strncpy(free_slot, (ptr + index), 8);
		printf("index %d,%d - %s\n",index, i+1, free_slot);
        if(index==-1) break;
    }

    close(fd_w);
	close(fd_r);
    unlink(fifo_w);
    unlink(fifo_r);

    //  sprintf(ptr,"%s",message0);
    //  ptr += strlen(message0);
    //  sprintf(ptr,"%s",message1);
    //  ptr += strlen(message1);
    //  sprintf(ptr,"%s",message2);
    //  ptr += strlen(message2);
 
     return 0;
 }
 