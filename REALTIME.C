#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define HEAP_SIZE 2048   // 2 KB fake heap
static uint8_t heap[HEAP_SIZE];
static size_t heap_top = 0;

// Simple bump allocator
void* my_malloc(size_t size) {
    if (size == 0) size = 1;

    if (heap_top + size > HEAP_SIZE) {
        return NULL;
    }

    void* ptr = &heap[heap_top];
    heap_top += size;
    return ptr;
}

void my_reset() {
    heap_top = 0;
}

// Ubuntu-style process listing
void show_processes() {
    FILE *fp = popen("ps aux", "r");  // Ubuntu's common command
    if (!fp) {
        printf("Error executing ps aux\n");
        return;
    }

    char buffer[256];
    printf("\n----- Running Processes (Ubuntu 'ps aux') -----\n");
    while (fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }
    printf("----- End of List -----\n\n");

    pclose(fp);
}

int main() {
    int choice;
    size_t size;
    void* ptr;

    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. List all running processes\n");
        printf("2. Allocate memory\n");
        printf("3. Reset memory\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                // CASE 1: Ubuntu process list
                show_processes();
                break;

            case 2:
                // CASE 2: Allocate memory
                printf("Enter number of bytes to allocate: ");
                scanf("%zu", &size);

                ptr = my_malloc(size);
                if (ptr == NULL) {
                    printf("Allocation FAILED (not enough heap space)\n");
                } else {
                    printf("Allocated %zu bytes at %p\n", size, ptr);
                    printf("Heap used: %zu / %d bytes\n", heap_top, HEAP_SIZE);
                }
                break;

            case 3:
                // CASE 3: Reset memory
                my_reset();
                printf("Memory reset successful.\n");
                break;

            case 4:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}