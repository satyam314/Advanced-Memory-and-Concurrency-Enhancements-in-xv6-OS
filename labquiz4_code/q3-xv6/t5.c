#include "types.h"
#include "user.h"

/*

Block and wakeup functionality

*/

int main(){
    initPubSub();
    int r = fork();
    if (r == 0) {
        
        registerPub();
        int buff[10] = {20,21,22,23,24,25,26,27,28,29};
        publish(buff,10);
        printf(1,"[Child1] published: ");
        for (int i=0; i < 10; i++) {
            printf(1,"%d ",buff[i]);
        }
        printf(1,"\n");

    }
    else {
        r = fork();
        if (r == 0) {

            registerSub();
            int buff[5];
            retrieve(buff,5);
            sleep(100);
            printf(1,"[Child2] retrieved: ");
            for (int i=0; i < 5; i++) {
                printf(1,"%d ",buff[i]);
            }
            printf(1,"\n");

        }
        else {
            r = fork(); 
            if (r == 0) {

                registerSub();
                int buff[15];
                retrieve(buff,15);
                sleep(100);
                printf(1,"[Child3] retrieved: ");
                for (int i=0; i < 15; i++) {
                    printf(1,"%d ",buff[i]);
                }
                printf(1,"\n");
                retrieve(buff,15);
                sleep(100);
                printf(1,"[Child3] retrieved: ");
                for (int i=0; i < 15; i++) {
                    printf(1,"%d ",buff[i]);
                }
                printf(1,"\n");

            }
            else {

                sleep(100);
                wait();
                int msg[3] = {1,2,3};
                registerPub();
                publish(msg,3);
                printf(1,"[Parent] published: ");
                for (int i=0; i < 3; i++) {
                    printf(1,"%d ",msg[i]);
                }
                printf(1,"\n");
                int msg2[3] = {4,5,6};
                publish(msg2,3);
                printf(1,"[Parent] published: ");
                for (int i=0; i < 3; i++) {
                    printf(1,"%d ",msg2[i]);
                }
                printf(1,"\n");
                wait();
                int msg3[4] = {7,8,9,10};
                publish(msg3,4);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 4; i++) {
                    printf(1,"%d ",msg3[i]);
                }
                printf(1,"\n");
                
                publish(msg,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++) {
                    printf(1,"%d ",msg[i]);
                }
                printf(1,"\n");
                publish(msg2,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++) {
                    printf(1,"%d ",msg2[i]);
                }
                printf(1,"\n");
                publish(msg3,4);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 4; i++) {
                    printf(1,"%d ",msg3[i]);
                }
                printf(1,"\n");

                publish(msg,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++) {
                    printf(1,"%d ",msg[i]);
                }
                printf(1,"\n");
                publish(msg2,3);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 3; i++) {
                    printf(1,"%d ",msg2[i]);
                }
                printf(1,"\n");
                publish(msg3,4);
                printf(1,"[Parent] published: ");
                for (int i = 0; i < 4; i++) {
                    printf(1,"%d ",msg3[i]);
                }
                printf(1,"\n");
                wait();

            }
        }
    }
    exit();
}