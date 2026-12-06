#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define DEPOSITORS  4
#define WITHDRAWERS 4

long long balance = 0;
pthread_mutex_t mtx;
pthread_spinlock_t spin;
int use_spin, long_cs, iters;

void lock(void)   { use_spin ? pthread_spin_lock(&spin)   : pthread_mutex_lock(&mtx); }
void unlock(void) { use_spin ? pthread_spin_unlock(&spin) : pthread_mutex_unlock(&mtx); }

void *teller(void *arg) {
    int delta = *(int *)arg;
    for (int i = 0; i < iters; i++) {
        lock();
        balance += delta;
        if (long_cs) usleep(100);
        unlock();
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s mutex|spin short|long\n", argv[0]); return 1; }
    use_spin = !strcmp(argv[1], "spin");
    long_cs  = !strcmp(argv[2], "long");
    iters    = long_cs ? 2000 : 1000000;

    pthread_mutex_init(&mtx, NULL);
    pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE);

    int deposit = +1, withdraw = -1;
    pthread_t t[DEPOSITORS + WITHDRAWERS];
    for (int i = 0; i < DEPOSITORS; i++)  pthread_create(&t[i], NULL, teller, &deposit);
    for (int i = 0; i < WITHDRAWERS; i++) pthread_create(&t[DEPOSITORS + i], NULL, teller, &withdraw);
    for (int i = 0; i < DEPOSITORS + WITHDRAWERS; i++) pthread_join(t[i], NULL);

    printf("Bank of Threads [%s lock, %s critical section]\n", argv[1], argv[2]);
    printf("  %d depositors, %d withdrawers, %d transactions each\n", DEPOSITORS, WITHDRAWERS, iters);
    printf("  closing balance = %lld %s\n", balance,
           balance == 0 ? "-> books balance, auditor goes home" : "-> money vanished, auditor called!");

    pthread_mutex_destroy(&mtx);
    pthread_spin_destroy(&spin);
    return 0;
}

