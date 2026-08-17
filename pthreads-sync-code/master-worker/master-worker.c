#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>
#include <pthread.h>

int item_to_produce, curr_buf_size , item_to_consume, curr_read_size;
int total_items, max_buf_size, num_workers, num_masters;

int *buffer;

pthread_cond_t cond_producer, cond_consumer;
pthread_mutex_t  lock;
int num_produce = 0 , num_consume = 0;

void print_produced(int num, int master) {
  printf("Produced %d by master %d\n", num, master);
}

void print_consumed(int num, int worker) {
  printf("Consumed %d by worker %d\n", num, worker);
  
}


//produce items and place in buffer
//modify code below to synchronize correctly
void *generate_requests_loop(void *data)
{
  int thread_id = *((int *)data);

  while(1)
    {
        pthread_mutex_lock(&lock);
        while (num_produce != thread_id)
        {
            if(item_to_produce >= total_items) {
              break;
            }
            pthread_cond_wait(&cond_producer,&lock);
        }
        if(item_to_produce >= total_items) {
            pthread_mutex_unlock(&lock);
            break;
        }
        while (buffer[curr_buf_size] != -1)
        {
            pthread_cond_wait(&cond_producer,&lock);
        }
        buffer[curr_buf_size++] = item_to_produce;
        curr_buf_size %= max_buf_size;
        print_produced(item_to_produce, thread_id);
        item_to_produce++;
        num_produce = (num_produce + 1) % num_masters;
        pthread_cond_broadcast(&cond_consumer);
        pthread_mutex_unlock(&lock);
        pthread_cond_broadcast(&cond_producer);
    }
  return 0;
}

//write function to be run by worker threads
//ensure that the workers call the function print_consumed when they consume an item
void *consume_requests_loop(void *data)
{
    int thread_id = *((int *)data);

    while(1)
      {
          pthread_mutex_lock(&lock);
          while (num_consume != thread_id)
          {
              if(item_to_consume >= total_items) {
                  break;
              }
              pthread_cond_wait(&cond_consumer,&lock);
          }
          if(item_to_consume >= total_items) {
              pthread_mutex_unlock(&lock);
              break;
          }
          while (buffer[curr_read_size] == -1)
          {
              pthread_cond_wait(&cond_consumer,&lock);
          }
          int val = buffer[curr_read_size];
          buffer[curr_read_size++] = -1;
          curr_read_size %= max_buf_size;
          print_consumed(val, thread_id);
          item_to_consume++;
          num_consume = (num_consume + 1) % num_workers;
          pthread_cond_broadcast(&cond_producer);
          pthread_mutex_unlock(&lock);
          pthread_cond_broadcast(&cond_consumer);
      }
    return 0;
}


int main(int argc, char *argv[])
{
    
    pthread_mutex_init(&lock,NULL);
    pthread_cond_init(&cond_producer,NULL);
    pthread_mutex_init(&lock,NULL);
    pthread_cond_init(&cond_consumer,NULL);

  int *master_thread_id , *worker_thread_id;
  pthread_t *master_thread , *worker_thread;
  item_to_produce = item_to_consume = 0;
  curr_buf_size =curr_read_size = 0;
  
  int i;
  
   if (argc < 5) {
    printf("./master-worker #total_items #max_buf_size #num_workers #masters e.g. ./exe 10000 1000 4 3\n");
    exit(1);
  }
  else {
    num_masters = atoi(argv[4]);
    num_workers = atoi(argv[3]);
    total_items = atoi(argv[1]);
    max_buf_size = atoi(argv[2]);
  }
    

   buffer = (int *)malloc (sizeof(int) * max_buf_size);

  for (int i = 0 ; i < max_buf_size ; i++)
    buffer[i] = -1;

   //create master producer threads
   master_thread_id = (int *)malloc(sizeof(int) * num_masters);
   master_thread = (pthread_t *)malloc(sizeof(pthread_t) * num_masters);
  for (i = 0; i < num_masters; i++)
    master_thread_id[i] = i;

  for (i = 0; i < num_masters; i++)
    pthread_create(&master_thread[i], NULL, generate_requests_loop, (void *)&master_thread_id[i]);
  
  //create worker consumer threads
    worker_thread = (pthread_t *) malloc(sizeof(pthread_t) * num_workers);
    worker_thread_id = (int*)malloc(sizeof(int) * num_workers);
  for (i = 0 ; i < num_workers ; i++)
  {
    worker_thread_id[i] = i;
    pthread_create(&worker_thread[i],NULL,consume_requests_loop,(void*)&worker_thread_id[i]);
  }
  
  //wait for all threads to complete
  for (i = 0; i < num_masters; i++)
    {
      pthread_join(master_thread[i], NULL);
      printf("master %d joined\n", i);
    }
  for (i = 0; i < num_workers; i++)
    {
      pthread_join(worker_thread[i], NULL);
      printf("worker %d joined\n", i);
    }
  
  /*----Deallocating Buffers---------------------*/
  free(buffer);
  free(master_thread_id);
  free(master_thread);
  free(worker_thread);
  free(worker_thread_id);
  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond_producer);
  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond_consumer);
  
  return 0;
}