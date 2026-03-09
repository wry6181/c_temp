#include <_time.h>
#include <pthread.h>
#include <stdio.h>
#include "std.h"
#include "log.h"
#include <sys/_pthread/_pthread_t.h>
#include <unistd.h>

void* foo(void* args) {
    pthread_t currentThread = pthread_self();
    while(true) {
        printf("running %lu\n", (unsigned long)currentThread);
        sleep(1);
    }
    return NULL;
}

int main(void) {
    mem_arena* log_arena = arena_create(MByte(1));

    log_frame_begin(log_arena);

    pthread_t thread;

    int status;
    status = pthread_create(&thread, NULL, foo, (void*)"alma");
    if (status != 0) {
        ERROR_EMIT(STR8_LIT("error"));
        exit(-1);
    }

    sleep(5);

    WARNING_EMIT(STR8_LIT("main tread"));

    pthread_cancel(thread);

    pthread_join(thread, NULL);

    log_print(log_arena, LOG_LEVEL_WARNING);

    arena_destroy(log_arena);

    return 0;
}
