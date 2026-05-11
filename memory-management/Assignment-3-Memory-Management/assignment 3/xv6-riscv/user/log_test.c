#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

uint16 global_i = 0;
static inline uint64 align(uint64 addr){
    return (addr + 3) & ~3;}

int msg_proc_main(int n);
int main(int argc, char *argv[]) {
    int childs_num;
    if (argc == 2) {
        childs_num = atoi(argv[1]);
        if (childs_num < 1) {
            printf("error: argument should be positive\n");
            return 1;
        }
    } else {
        childs_num = 4;
    }
    return msg_proc_main(childs_num);
}

int turn_number_to_string(int number, char* buffer) {
     if (number == 0) {
        buffer[0] = '0';
        return 1;}
    int len = 0;
    int temp = number;
    while (temp > 0) {
        buffer[len++] = (temp % 10) + '0';
        temp /= 10;
    }
    int i = 0;
    while (i < len / 2) {
        char t = buffer[i];
        buffer[i] = buffer[len - 1 - i];
        buffer[len - 1 - i] = t;
        i++;
    }
    return len;
}

int ch_proc(char* shared_buff){
    char* message = "Hello! glad to see you.\n ";
    int lenth = strlen(message);
    int address = 0;
    unsigned int label;
    while (address < 4096){
       label = (global_i << 16) | (lenth & 0xFFFF);
        unsigned int start;
        while ((address < 4092) && (start = __sync_val_compare_and_swap((uint32 *)(shared_buff + address),0,label))!=0){
            address = address + 4 + (start & 0xFFFF);
            address = align(address);
        }
        address += 4;
        for (int i = 0; i < lenth && address<4096; i++) {
            shared_buff[address++] = message[i];
        }
        address = align(address); 
        sleep(1);
    }
    return 0;
}

int p_proc(int num, char* buf){
    unsigned int label;
    int address = 0;
    int total_messages = 0;
    while (address < 4092){
        while ((label = __sync_val_compare_and_swap((uint32 *)(buf + address),0,0))==0);
        uint16 i = label >> 16;
        uint16 lenth = label & 0xFFFF;
        address+=4;
        //checking if the message fits in buffer
        if (address + lenth > 4096){
            break;}
        //print the message
        printf("parent: child index %d says: ", i);
        for (int i = 0; i < lenth; i++){
            write(1, buf + address + i, 1);
        }
        total_messages++;
        address += lenth;
        address = align(address);
    }
    for (int i = 0; i < num; i++){
        wait(0);}
    free(buf);
    printf("\nTotal messages printed: %d\n", total_messages);
    return 0;
}

int msg_proc_main(int num_children){
    char *buffer = malloc(4096);
    if (!buffer) {
        printf("error: malloc failed\n");
        return 1;}
    memset(buffer, 0, 4096);
    uint64 buffer_va = (uint64)buffer;
    int parent_pid = getpid();
    //fork n children processes
    int child_id = 1;
    while (child_id <= num_children) {
        int pid = fork();
        if (pid < 0) {
            printf("error: fork %d failed\n", child_id);
            free(buffer);
            return 1;}
        if (pid == 0) {
            global_i = (uint16)child_id;
            break;}
        child_id++;
    }
    if (global_i > 0) {
        free(buffer);//free original buffer before remapping
        uint64 mapped_va = map_shared_pages(parent_pid, (void *)buffer_va, 4096);
        if (mapped_va <= 0) {
            printf("error: map_shared_pages failed\n");
            return 1;
        }
        buffer = (char *)mapped_va;
        return ch_proc(buffer);
    } 
    return p_proc(num_children, buffer);    
}

