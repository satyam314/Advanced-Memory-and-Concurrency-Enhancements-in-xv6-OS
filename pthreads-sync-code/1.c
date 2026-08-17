#include <stdio.h>
#include <assert.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t m;

void *mythread(void *arg) {
    int i;
    for(i = 0; i < 100000; i++) {
        pthread_mutex_lock(&m);
        counter = counter + 1;
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

int main() {
    pthread_t p[10];
    printf("main: begin (counter = %d)\n", counter);
    for(int i = 0; i < 10; i++) {
        pthread_create(&p[i], NULL, mythread, "A");
    }

    for(int i = 0; i < 10; i++) {
        pthread_join(p[i], NULL);
    }

    printf("main: done with both (counter = %d)\n", counter);
    return 0;
}