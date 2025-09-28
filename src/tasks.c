#include "tasks.h"

// Define the directory and file paths
// TODO: Change these paths to be dynamic based on the user's home directory
#define TASKS_DIR "/home/gabrielvalderramos/.c-todo"
#define TASKS_FILE "/home/gabrielvalderramos/.c-todo/tasks.txt"


int check_directory_exists(const char* dir_name) {
    struct stat st = {0};
    return (stat(dir_name, &st) == 0);
}


int create_directory_if_not_exists(const char* dir_name) {
    if (!check_directory_exists(dir_name)) {
        if (mkdir(dir_name, 0755) == -1) {
            perror("Error creating directory");
            return -1;
        }
    }
    return 0;
}

int create_file_if_not_exists(const char* file_name) {
    FILE* file = fopen(file_name, "a");
    if (file == NULL) {
        perror("Error creating file");
        return -1;
    } else {
        fclose(file);
    }
    return 0;
}


int add_task(const char* task) {
    if (create_directory_if_not_exists(TASKS_DIR) == -1) {
        return -1;
    }
    if (create_file_if_not_exists(TASKS_FILE) == -1) {
        return -1;
    }
    FILE* file = fopen(TASKS_FILE, "a");
    if (file == NULL) {
        perror("Error opening file for appending");
        return -1;
    }
    fprintf(file, "%s\n", task);
    fclose(file);
    return 0;
}

int list_tasks() {
    FILE* file = fopen(TASKS_FILE, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return -1;
    }
    char line[256];
    int index = 1;
    while (fgets(line, sizeof(line), file)) {
        printf("%d. %s", index++, line);
    }
    fclose(file);
    return 0;
}

int mark_task_as_done(int task_index) {
    FILE* file = fopen(TASKS_FILE, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return -1;
    }
    char** tasks = NULL;
    size_t count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (count == task_index - 1) {
            // Mark this task as done
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0'; // Remove newline
            }
            char done_line[261];
            snprintf(done_line, sizeof(done_line), "[x] %s\n", line);
            tasks = realloc(tasks, sizeof(char*) * (count + 1));
            tasks[count] = strdup(done_line);
        } else {
            tasks = realloc(tasks, sizeof(char*) * (count + 1));
            tasks[count] = strdup(line);
        }      
        count++;
    }
    fclose(file);

    // Write all tasks back to the file
    file = fopen(TASKS_FILE, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        // Free allocated memory before returning
        for (size_t i = 0; i < count; ++i) free(tasks[i]);
        free(tasks);
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        fputs(tasks[i], file);
        free(tasks[i]);
    }
    free(tasks);
    fclose(file);
    return 0;
}

int mark_task_as_undone(int task_index) {
    FILE* file = fopen(TASKS_FILE, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return -1;
    }
    char** tasks = NULL;
    size_t count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (count == task_index - 1) {
            // Mark this task as undone
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0'; // Remove newline
            }
            char undone_line[261];
            if (strncmp(line, "[x] ", 4) == 0) {
                snprintf(undone_line, sizeof(undone_line), "%s\n", line + 4);
            } else {
                snprintf(undone_line, sizeof(undone_line), "%s\n", line);
            }
            tasks = realloc(tasks, sizeof(char*) * (count + 1));
            tasks[count] = strdup(undone_line);
        } else {
            tasks = realloc(tasks, sizeof(char*) * (count + 1));
            tasks[count] = strdup(line);
        }      
        count++;
    }
    fclose(file);

    // Write all tasks back to the file
    file = fopen(TASKS_FILE, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        // Free allocated memory before returning
        for (size_t i = 0; i < count; ++i) free(tasks[i]);
        free(tasks);
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        fputs(tasks[i], file);
        free(tasks[i]);
    }
    free(tasks);
    fclose(file);
    return 0;
} 

int clean_completed_tasks() {
    FILE* file = fopen(TASKS_FILE, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return -1;
    }
    char** tasks = NULL;
    size_t count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "[x] ", 4) != 0) {
            tasks = realloc(tasks, sizeof(char*) * (count + 1));
            tasks[count] = strdup(line);
            count++;
        }
    }
    fclose(file);

    // Write remaining tasks back to the file
    file = fopen(TASKS_FILE, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        // Free allocated memory before returning
        for (size_t i = 0; i < count; ++i) free(tasks[i]);
        free(tasks);
        return -1;
    }
    for (size_t i = 0; i < count; ++i) {
        fputs(tasks[i], file);
        free(tasks[i]);
    }
    free(tasks);
    fclose(file);
    return 0;
}   