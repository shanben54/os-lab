//信号量测试
#include<iostream>
#include<semaphore.h>
#include<pthread.h>
#include<unistd.h>

sem_t spots;

void* work(void* arg){
    sem_wait(&spots);
    sleep(2);
    std::cout<<"停车\n";
    sem_post(&spots);
    return NULL;
}

int main(){
    sem_init(&spots,0,3);
    pthread_t t1,t2,t3,t4,t5;
    pthread_create(&t1,NULL,work,NULL);
    pthread_create(&t2,NULL,work,NULL);
    pthread_create(&t3,NULL,work,NULL);
    pthread_create(&t4,NULL,work,NULL);
    pthread_create(&t5,NULL,work,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_join(t3,NULL);
    pthread_join(t4,NULL);
    pthread_join(t5,NULL);

    sem_destroy(&spots);
    return 0;
}