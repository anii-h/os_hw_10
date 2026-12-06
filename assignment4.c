#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define N 5

sem_t semA, semB, semC;

typedef struct { char name; sem_t *mine, *next; } Runner;

void *run(void *arg) {
    Runner *r = arg;
    for (int i = 0; i < N; i++) {
        sem_wait(r->mine);
        printf("Thread %c: %c %d\n", r->name, r->name, i);
        sem_post(r->next);
    }
    return NULL;
}

int main(void) {
    sem_init(&semA, 0, 1);
    sem_init(&semB, 0, 0);
    sem_init(&semC, 0, 0);

    printf("Relay race: A -> B -> C, %d laps. C leaves the blocks first, but has no baton.\n\n", N);

    Runner r[3] = { {'A', &semA, &semB}, {'B', &semB, &semC}, {'C', &semC, &semA} };
    pthread_t t[3];
    for (int i = 2; i >= 0; i--) pthread_create(&t[i], NULL, run, &r[i]);
    for (int i = 0; i < 3; i++) pthread_join(t[i], NULL);

    printf("\nFinish line. Baton never dropped.\n");

    sem_destroy(&semA);
    sem_destroy(&semB);
    sem_destroy(&semC);
    return 0;
}

