#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 5

/* Global variable shared by threads */
long Sum = 0; 

/* The thread function */
void* Summation(void* Param)
{
    int Upper = *(int*)Param;
    pthread_t ThreadID = pthread_self();

    printf("Thread %lu started...\n", (unsigned long)ThreadID);

    /* Do work */
    for (int i = 1; i <= Upper; i++)
    {
        Sum += i;
        usleep(100000); // Sleep 100ms to keep thread alive longer
    }

    printf("Thread %lu completed.\n", (unsigned long)ThreadID);
    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <number>\n", argv[0]);
        return 1;
    }

    int Param = atoi(argv[1]);
    pthread_t threads[NUM_THREADS];
    int rc;

    printf("Main: Preparing to launch %d threads.\n", NUM_THREADS);

    sleep(2); // Short pause before starting

    for (int i = 0; i < NUM_THREADS; i++)
    {
        // Create a new thread
        rc = pthread_create(&threads[i], NULL, Summation, &Param);

        if (rc)
        {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    printf("Main: %d threads running...\n", NUM_THREADS);

    // Wait for all threads to finish (Equivalent to WaitForMultipleObjects)
    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Main: Final sum = %ld\n", Sum);

    return 0;
}
