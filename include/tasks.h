#ifndef TASKS_H
#define TASKS_H

#include <sys/stat.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

int add_task(const char* task);
int list_tasks();
int mark_task_as_done(int task_index);
int mark_task_as_undone(int task_index);
int clean_completed_tasks();

#endif