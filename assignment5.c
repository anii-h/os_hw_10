#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define K 3
#define N 8

sem_t printers;
pthread_mutex_t office_mutex;
int busy[K];
int active = 0, max_active = 0;

const char *printer_name[K] = { "Inkspresso", "Tonerella", "Jamzilla" };
const char *document[N] = {
    "thesis_FINAL_v7.pdf", "cat_memes.png", "taxes_2026.xlsx", "homework10.c",
    "resume.docx", "pizza_menu.pdf", "boarding_pass.pdf", "love_letter.txt"
};

void *job(void *arg) {
    int id = *(int *)arg;
    unsigned seed = id;

    sem_wait(&printers);

    pthread_mutex_lock(&office_mutex);
    int p = 0;
    while (busy[p]) p++;
    busy[p] = 1;
    active++;
    if (active > max_active) max_active = active;
    printf("[%d/%d busy] Job %d prints %-20s on %s\n", active, K, id, document[id - 1], printer_name[p]);
    pthread_mutex_unlock(&office_mutex);

    usleep(100000 + rand_r(&seed) % 200000);

    pthread_mutex_lock(&office_mutex);
    busy[p] = 0;
    active--;
    printf("[%d/%d busy] Job %d done, %s is free\n", active, K, id, printer_name[p]);
    pthread_mutex_unlock(&office_mutex);

    sem_post(&printers);
    return NULL;
}

int main(void) {
    sem_init(&printers, 0, K);
    pthread_mutex_init(&office_mutex, NULL);

    printf("Office print room: %d printers, %d jobs in the queue.\n\n", K, N);

    pthread_t t[N];
    int ids[N];
    for (int i = 0; i < N; i++) { ids[i] = i + 1; pthread_create(&t[i], NULL, job, &ids[i]); }
    for (int i = 0; i < N; i++) pthread_join(t[i], NULL);

    printf("\nPeak printers in use: %d (limit %d) -> %s\n", max_active, K,
           max_active <= K ? "OK, nobody fought over a printer" : "VIOLATION, paper everywhere");

    sem_destroy(&printers);
    pthread_mutex_destroy(&office_mutex);
    return 0;
}

