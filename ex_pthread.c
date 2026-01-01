#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *my_thread(void *arg) {
    int *result = malloc(sizeof(int));
    *result = 42;
    return result;  // returns void*
}

int main() {
    pthread_t thread;
    void *return_value;  // Declare a void* to receive the return
    
    pthread_create(&thread, NULL, my_thread, NULL);
    pthread_join(thread, &return_value);  // Pass address of return_value
    
    int *result = (int *)return_value;
    printf("Thread returned: %d\n", *result);
    free(result);
    return 0;
}
