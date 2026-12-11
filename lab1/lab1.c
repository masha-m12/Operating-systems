#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define EVENT_COUNT 5

typedef struct {
    int id;
}
Event;

typedef struct {
    pthread_mutex_t mutex;
    pthread_cond_t condition;
    int ready;
    int stopping;
    void *data;
}
Monitor;

Monitor monitor = {
    .mutex = PTHREAD_MUTEX_INITIALIZER,
    .condition = PTHREAD_COND_INITIALIZER,
};

void provide(Monitor *m, void *data) {
    pthread_mutex_lock(&m->mutex);
    while (m->ready) {
        pthread_cond_wait(&m->condition, &m->mutex);
    }
    m->data = data;
    m->ready = 1;
    printf("Отправлено событие №%d\n", ((Event *)data)->id);
    pthread_cond_signal(&m->condition);
    pthread_mutex_unlock(&m->mutex);
}

int consume(Monitor *m) {
    pthread_mutex_lock(&m->mutex);
    while (!m->ready && !m->stopping) {
        pthread_cond_wait(&m->condition, &m->mutex);
    }

    if (m->stopping && !m->ready) {
        pthread_mutex_unlock(&m->mutex);
        return 0;
    }

    Event *event = m->data;
    m->data = NULL;
    m->ready = 0;
    printf("Обработано событие №%d\n", event->id);
    pthread_cond_signal(&m->condition);
    pthread_mutex_unlock(&m->mutex);

    free(event);
    return 1;
}

void *producer(void *arg) {
    Monitor *m = arg;
    for (int i = 1; i <= EVENT_COUNT; i++) {
        sleep(1);
        Event *e = malloc(sizeof(Event));
        if (!e) break;
        e->id = i;
        provide(m, e);
    }
    pthread_mutex_lock(&m->mutex);
    m->stopping = 1;
    pthread_cond_broadcast(&m->condition);
    pthread_mutex_unlock(&m->mutex);
    return NULL;
}

void *consumer(void *arg) {
    while (consume(arg));
    return NULL;
}

int main(void) {
    pthread_t producer_thread, consumer_thread;

    pthread_create(&consumer_thread, NULL, consumer, &monitor);
    pthread_create(&producer_thread, NULL, producer, &monitor);

    pthread_join(producer_thread, NULL);
    pthread_join(consumer_thread, NULL);

    pthread_cond_destroy(&monitor.condition);
    pthread_mutex_destroy(&monitor.mutex);
    return 0;
}