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
#include "ltr303.h"

pthread_mutex_t lock;
pthread_mutex_t lock_i2c;
int data = 0;

uint16_t ch0;
uint16_t ch1;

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

//Producer
void* ltr303_read(void* arg)
{
    while(1)
    {
        if(has_new_data() == 1)
        {
            pthread_mutex_lock(&lock);
            ch1 = sample_data_ch1();          
            ch0 = sample_data_ch0();
            pthread_mutex_unlock(&lock);
        }
    }
}

//Consumer
void* ltr303_write(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&lock);
        printf("CH1: %d \n", ch1);
        printf("CH0: %d \n", ch0);
        pthread_mutex_unlock(&lock);

        sleep(1);
    }
}

int main(void)
{  
    srand(time(NULL));

    int pthread_create(pthread_t *restrict thread, const pthread_attr_t *restrict attr, void *(*start_routine)(void *), void *restrict arg);
    int pthread_join(pthread_t thread, void **retval);
    int pthread_cancel(pthread_t thread);

    pthread_t thread0, thread1;

    int adapter_nr = 1;
    float lux;

    int meny_val;
    int gain_current;
    int gain_min;
    int gain_max;

    file = init(adapter_nr);
    if (set_active() == 1);
    {
        pthread_create(&thread0, NULL, ltr303_read, NULL);
        pthread_create(&thread1, NULL, ltr303_write, NULL);
        while(1)
        {
            /*
            printf("0. Gain 1x\n");
            printf("1. Gain 2x\n");
            printf("2. Gain 4x\n");
            printf("3. Gain 8x\n");
            printf("6. Gain 48x\n");
            printf("7. Gain 96x\n");
            printf(": ");
            */
            scanf("%d", &meny_val);

            pthread_mutex_lock(&lock);
            set_gain(meny_val);
            pthread_mutex_unlock(&lock);
        }
        pthread_cancel(thread0);
        pthread_cancel(thread1);

        pthread_join(thread0, NULL);
        pthread_join(thread0, NULL);

        pthread_mutex_destroy(&lock);
    }

    //printf("Början!\n");

    //FÖRBEREDELSE 1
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

    /*
    //FÖRBEREDELSE 2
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
    */
}
