#include <stdio.h>
#include <assert.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t m;

void *mythread(void *arg) {
    int i=(int) arg;
    pthread_mutex_lock(&m);
    printf("I am thread %d\n",i);
    pthread_mutex_unlock(&m);
    return NULL;
}

int main() {
    pthread_t p[10];
    printf("main: begin (counter = %d)\n", counter);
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