#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mtx;
pthread_spinlock_t spin;
enum { RACE, MUTEX, SPIN } mode;

void *turnstile(void *arg) {
    (void)arg;
    for (int i = 0; i < M; i++) {
        if (mode == MUTEX) pthread_mutex_lock(&mtx);
        if (mode == SPIN)  pthread_spin_lock(&spin);
        counter++;
        if (mode == MUTEX) pthread_mutex_unlock(&mtx);
        if (mode == SPIN)  pthread_spin_unlock(&spin);
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: %s race|mutex|spin\n", argv[0]); return 1; }
    mode = !strcmp(argv[1], "mutex") ? MUTEX : !strcmp(argv[1], "spin") ? SPIN : RACE;

    pthread_mutex_init(&mtx, NULL);
    pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE);

    pthread_t gates[N];
    for (int i = 0; i < N; i++) pthread_create(&gates[i], NULL, turnstile, NULL);
    for (int i = 0; i < N; i++) pthread_join(gates[i], NULL);

    long long expected = (long long)N * M;
    printf("Stadium [%s]: %d gates x %d fans\n", argv[1], N, M);
    printf("  expected = %lld\n  counted  = %lld\n", expected, counter);
    if (counter != expected)
        printf("  -> %lld fans slipped in uncounted. Fire marshal is not happy.\n", expected - counter);
    else
        printf("  -> every fan accounted for.\n");

    pthread_mutex_destroy(&mtx);
    pthread_spin_destroy(&spin);
    return 0;
}

