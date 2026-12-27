#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

void *thread_function(void *arg) {
    int *value = arg;

    printf("Thread function: Argument passed = %d\n", *value);

    return NULL;
}

int main() {
    pthread_t thread_id;
    int value = 42;

    int creation_result =
        pthread_create(&thread_id, NULL, thread_function, &value);

    if (creation_result != 0) {
        fprintf(stderr, "pthread_create failed: %s\n",
                strerror(creation_result));
        return EXIT_FAILURE;
    }

    int join_result = pthread_join(thread_id, NULL);

    if (join_result != 0) {
        fprintf(stderr, "pthread_join failed: %s\n",
                strerror(join_result));
        return EXIT_FAILURE;
    }

    printf("Main function: Thread has terminated\n");

    return EXIT_SUCCESS;
}
