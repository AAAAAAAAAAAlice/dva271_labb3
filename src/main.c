#include <stdio.h>
#include <linux/i2c-dev.h>
#include <linux/i2c.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <i2c/smbus.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

pthread_mutex_t lock;
int data = 0;

void* thread_function(void* arg)
{
    int *n = arg;

    int randNr = 1 + (rand() % 10); 

    sleep(randNr);
    printf("Hello from thread %d! Sleept for %d seconds\n", *n, randNr);
    
    return NULL;
}

void* ping_thread_function(void* arg) 
{
    while (1) 
    {
        printf("Ping thread...\n");
        sleep(1);
    }
    return NULL;
}

void* write_thread_function(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&lock);
        printf("Ändrar datat\n");
        data = 1 + (rand() % 10);
        pthread_mutex_unlock(&lock);

        sleep(1 + (rand() % 10));

    }
    return NULL;
}


void* read_thread_function(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&lock);
        printf("Värdet på datat: %d\n", data);
        pthread_mutex_unlock(&lock);
        
        sleep(1);
    }
    return NULL;
}


int main(void)
{  
    srand(time(NULL));

    int pthread_create(pthread_t *restrict thread, const pthread_attr_t *restrict attr, void *(*start_routine)(void *), void *restrict arg);
    int pthread_join(pthread_t thread, void **retval);
    int pthread_cancel(pthread_t thread);

    printf("Början!\n");

    //UPPGIFT 1
    /* 
    pthread_t thread0, thread1, thread2;

    int arg = 0;
    int arg1 = 1;

    pthread_create(&thread0, NULL, thread_function, &arg);
    pthread_create(&thread1, NULL, thread_function, &arg1);
    pthread_create(&thread2, NULL, ping_thread_function, &arg);
  
    sleep(10);

    pthread_cancel(thread2);
    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    */

    //UPPGIFT 2
    

    pthread_t thread0, thread1;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&thread0, NULL, write_thread_function, NULL);
    pthread_create(&thread1, NULL, read_thread_function, NULL);

    sleep(30);

    pthread_cancel(thread0);
    pthread_cancel(thread1);

    pthread_join(thread0, NULL);
    pthread_join(thread1, NULL);

    pthread_mutex_destroy(&lock);
    
    printf("Slutet!\n");
}

    
