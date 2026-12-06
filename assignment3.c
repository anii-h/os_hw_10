#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define BUFFER_SIZE 8
#define P 3
#define C 2
#define K 10

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

sem_t empty_slots, full_slots;
pthread_mutex_t buffer_mutex;

const char *bread[] = { "croissant", "baguette", "bagel", "pretzel", "brioche" };
#define BREADS (int)(sizeof bread / sizeof *bread)

void *baker(void *arg) {
    int id = *(int *)arg;
    for (int k = 0; k < K; k++) {
        int loaf = id * 100 + k;
        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);
        buffer[in_pos] = loaf;
        printf("Baker %d    bakes   %-9s #%d -> shelf %d\n", id, bread[loaf % BREADS], loaf, in_pos);
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
    }
    printf("Baker %d    hangs up the apron.\n", id);
    return NULL;
}

void *customer(void *arg) {
    int id = *(int *)arg;
    for (int k = 0; k < P * K / C; k++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);
        int loaf = buffer[out_pos];
        printf("Customer %d buys    %-9s #%d <- shelf %d\n", id, bread[loaf % BREADS], loaf, out_pos);
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }
    printf("Customer %d leaves with a full bag.\n", id);
    return NULL;
}

int main(void) {
    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&buffer_mutex, NULL);

    printf("The Bounded Bakery opens: %d bakers, %d customers, shelf fits %d.\n\n", P, C, BUFFER_SIZE);

    pthread_t b[P], c[C];
    int bid[P], cid[C];
    for (int i = 0; i < P; i++) { bid[i] = i + 1; pthread_create(&b[i], NULL, baker, &bid[i]); }
    for (int i = 0; i < C; i++) { cid[i] = i + 1; pthread_create(&c[i], NULL, customer, &cid[i]); }
    for (int i = 0; i < P; i++) pthread_join(b[i], NULL);
    for (int i = 0; i < C; i++) pthread_join(c[i], NULL);

    printf("\nBakery closed: %d baked, %d sold, shelf empty.\n", P * K, P * K);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);
    return 0;
}

