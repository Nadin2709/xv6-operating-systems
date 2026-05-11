#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    int unmapping;
    if (argc == 2) {
        unmapping = atoi(argv[1]);
    } else {
        unmapping = 0; 
    }

    char *buf = malloc(4096);
    if (!buf) {
        printf("failed to allocate memory for shared buffer\n");
        exit(1);}
    uint64 va = (uint64)buf;
    int p = getpid();
    int pid = fork();
    if (pid < 0) {
        printf("error: fork has failed\n");
        free(buf);
        exit(1);
    }
    //child - Hello daddy process
    if (pid == 0) {
        free(buf);// free parent's malloc in child
        printf("the size before mapping: %d bytes\n", (uint64)sbrk(0));
        //map shared pages from parent p at va into child
        uint64 value = map_shared_pages(p, (void*)va, 4096);
        if (!value) {
            printf("error: shared page mapping failed\n");
            exit(1);
        }
        printf("the size after mapping: %d bytes\n", (uint64)sbrk(0));
        strcpy((char *)value, "Hello daddy\n");//write string to shared memory

        if (unmapping) {
            int status = unmap_shared_pages((void *)value, 4096);
            if (status == 0) {
                printf("the memory has been unmapped\n");
                printf("the size after unmapping: %d bytes\n", (uint64)sbrk(0));
            } else {
                printf("error: the unmapping has failed\n");
            }
        } else {
            printf("unmapping is not needed now\n");
        }
        // malloc after unmapping to test heap alloc
        char *memory = malloc(40 * 4096);
        if (memory) {
            printf("memory allocation succeeded\n");
            printf("the size after malloc: %d bytes\n", (uint64)sbrk(0));
            free(memory);
        } else {
            printf("error: memory allocation failed after doing unmap\n");
        }
        exit(0);
    } 
    wait(0);//parent process child process to finish
    //parent prints the string written by child in shared memory
    printf("parent got a message from child saying: %s", (char *)buf);
    free(buf);
    exit(0);
}