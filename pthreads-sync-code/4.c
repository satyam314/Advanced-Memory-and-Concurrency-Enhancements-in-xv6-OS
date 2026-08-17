#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#include<stdlib.h>
#include<unistd.h>

pthread_cond_t c;
pthread_mutex_t m;
int nextthread=1;

void *mythread(void *arg) {
    int i=(int) arg;

    sleep(rand()%10+1);
    while(1){
    pthread_mutex_lock(&m);
    while(i!=nextthread){
        pthread_cond_wait(&c,&m);
    }
    printf("I am thread %d\n",i);
    nextthread=nextthread+1;
    if(nextthread==11) nextthread=1;
    pthread_cond_broadcast(&c);
    pthread_mutex_unlock(&m);
}
    
    return NULL;
}

int main() {
    pthread_t p[10];
    
    for(int i = 0; i < 10; i++) {
        int args=i+1;

        pthread_create(&p[i], NULL, mythread, args);
    }

    for(int i = 0; i < 10; i++) {
        pthread_join(p[i], NULL);
    }

    printf("I am the main thread\n");
    return 0;
}