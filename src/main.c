#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "common.h"
#include "tasks.h"

int main(int argc, char *argv[]) {
    print_menu();

    char input[256];
    printf("Enter your command: ");
    fgets(input, sizeof(input), stdin);
    while(strcmp(input, "exit\n") != 0) {
        print_menu();
        // printf("You entered: %s", input);
        
        char slicedCmd[4];
        strncpy(slicedCmd, input, 3);
        slicedCmd[3] = '\0';
        if (strcmp(slicedCmd, "add") == 0) {
            const char* new_task = sanatize_input(input, 4);
            printf("Adding a new task: %s\n", new_task);
            if (add_task(new_task)!= 0) {
                fprintf(stderr, "Failed to add task.\n");
            }
        } else if (strcmp(slicedCmd, "lis") == 0) {
            printf("Listing tasks...\n");
            if (list_tasks() != 0) {
                fprintf(stderr, "Failed to list tasks.\n");
            }
        } else if (strcmp(slicedCmd, "don") == 0) {
            const char* task_index_char = sanatize_input(input, 5);
            const int task_index = atoi(task_index_char);
            if (task_index <= 0) {
                fprintf(stderr, "Invalid task number.\n");
                continue;
            }
            printf("Marking task as done: %d\n", task_index);
            if (mark_task_as_done(task_index) != 0) {
                fprintf(stderr, "Failed to mark task as done.\n");
            }
        } else if (strcmp(slicedCmd, "und") == 0) {
            const char* task_index_char = sanatize_input(input, 7);
            const int task_index = atoi(task_index_char);
            if (task_index <= 0) {
                fprintf(stderr, "Invalid task number.\n");
                continue;
            }
            printf("Marking task as undone: %d\n", task_index);
            if (mark_task_as_undone(task_index) != 0) {
                fprintf(stderr, "Failed to mark task as undone.\n");
            }
        } else if (strcmp(slicedCmd, "cle") == 0) {
            printf("Cleaning completed tasks...\n");
            if (clean_completed_tasks() != 0) {
                fprintf(stderr, "Failed to clean completed tasks.\n");
            }
        } else {
            printf("Unknown command.\n");       
        }
        
        // Clear input buffer
        printf("Enter your command: ");
        fgets(input, sizeof(input), stdin);
    }
    return 0;
}