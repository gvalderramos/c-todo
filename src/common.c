#include "common.h"

void print_menu() {
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else 
    system("clear");
#endif
    printf("Welcome to the Console TODO list app\n");
    printf("=====================================\n");
    printf("Type 'add <task>' to add a new task.\n");
    printf("Type 'list' to list all tasks.\n");
    printf("Type 'done <task_number>' to mark a task as done.\n");
    printf("Type 'undone <task_number>' to mark a task as not done.\n");
    printf("Type 'clean' to remove all completed tasks.\n");
    printf("Type 'exit' to exit the application.\n");
    printf("=====================================\n");
}

char* sanatize_input(char* input, size_t start) {
    size_t len = strlen(input);
    if (start >= len) {
        return strdup("");
    }
    // Move the pointer to the start position
    char* sanitized = input + start;
    // Remove trailing newline if present
    char* newline_pos = strchr(sanitized, '\n');
    if (newline_pos) {
        *newline_pos = '\0';
    }
    return strdup(sanitized);
}