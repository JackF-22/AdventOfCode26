#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define BUFF_SIZE 256
#define MAX_ARR_SIZE 15
#define MAX_NUMS 10000

typedef struct {
    void (*fn)(char *, long a, long b);
    long a;
    long b;
} func;


void append(char *value, long a, long b) {
    int len = strlen(value);
    if (len == 1 && value[0] == '0') {
        snprintf(&value[0], sizeof(value), "%ld", a);
    }
    else {
        snprintf(&value[len], sizeof(value), "%ld", a);
        value[len+1] = '\0';
    }
}

void multiply(char *value, long a, long b) {
    long num1 = atoi(value);
    long product = num1 * a;
    snprintf(value, sizeof(value), "%ld", product);
}

void divide(char *value, long a, long b) {
    long num1 = atoi(value);
    long quotient = num1 / a;
    snprintf(value, sizeof(value), "%ld", quotient);
}

void replace(char *value, long a, long b) {
    int len = strlen(value);
    char num_char_a[2];
    snprintf(&num_char_a[0], sizeof(num_char_a), "%ld", a);
    num_char_a[1] = '\0';

    char num_char_b[2];
    snprintf(&num_char_b[0], sizeof(num_char_b), "%ld", b);
    num_char_b[1] = '\0';

    for (int i = 0; i < len; i++) {
        if (*(value + i) == num_char_a[0]) {
            value[i] = num_char_b[0];
        }
    }
}

void octal(char *value, long a, long b) {
    int len = strlen(value);
    long val = atoi(value);

    if (val == 0) {
        snprintf(value, sizeof(value), "%ld", val);
        return;
    }

    int digits = log2(val) / 3 + 1;

    int idx = digits-1;
    int *arr = malloc(digits * sizeof(int));

    while (val > 0) {
        int item = val % 8;
        arr[idx--] = item + '0';
        val /= 8;
    }

    char buff[digits+1];
    for (int i = 0; i < digits; i++) {
        snprintf(buff + i, sizeof(buff) - i, "%c", (char)arr[i]);
    }

    strcpy(value, buff); 
    free(arr);
}

void backspace(char *value, long a, long b) {
    int len = strlen(value);
    if (len == 1) {
        value[0] = 0 + '0';
    }
    else {
        value[len-1] = '\0';
    }
}


int num_cmds(FILE *fptr) {
    int res = 0;
    int c;
    while ((c = fgetc(fptr)) != EOF) {
        if (c == ']') {
            res++;
        }
    }
    rewind(fptr);
    return res;
}


void push(func **func_list, int added, char *cmd) {
    func_list[added] = malloc(sizeof(func));
    if (cmd[0] == '*') {
        *func_list[added] = (func){ multiply, atoi(&cmd[1]), 0 };
    }
    else if (cmd[0] == '/') {
        int a = atoi(&cmd[1]);
        *func_list[added] = (func){ divide, a, 0 };
    }
    else if (cmd[0] == 'o') {
        *func_list[added] = (func){ octal, 0, 0 };
    }
    else if (cmd[0] == 'b') {
        *func_list[added] = (func){ backspace, 0, 0 };
    }
    else {
        if (strlen(cmd) == 1) {
            int a = atoi(&cmd[0]);
            *func_list[added] = (func){ append, a, 0 };
        }
        else {
            int a = atoi(&cmd[0]);
            int b = atoi(&cmd[3]);
            *func_list[added] = (func){ replace, a, b };
        }
    }
}


func **parse(FILE *fptr, int cmds) {
    func **func_list = malloc(cmds * sizeof(func*));
    // char cmd[MAX_ARR_SIZE] = { 0 };
    int c;
    int idx = 0;
    int added = 0;
    char *new_cmd = malloc(MAX_ARR_SIZE);

    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\r' || c == '\n') {
            continue;
        }
        else if (c == '[') {
            idx = 0;
        }
        else if (c == ']') {
            push(func_list, added, new_cmd);
            memset(new_cmd, 0, MAX_ARR_SIZE);
            added++;
        }
        else if (c == ' ') {
            continue;
        }
        else {
            *(new_cmd + idx) = c;
            idx++;
        }
    }

    rewind(fptr);
    return func_list;
}


void check_visited(int *visited, int *len, char *tmp, int *check_list) {
    int not_found = 1;
    int num = atoi(tmp);
    for (int i = 0; i < *len; i++) {
        if (*(visited + i) == num) {
            not_found = 0;
        }
    }
    if (not_found) {
        visited[*len] = num;
        (*len)++;
        check_list[num] = 1;
    }
}


int num_different(func **func_list, int cmds) {
    char *buffer = malloc(BUFF_SIZE);
    char *first_tmp = malloc(BUFF_SIZE);
    char *second_tmp = malloc(BUFF_SIZE);
    char *third_tmp = malloc(BUFF_SIZE);

    strcpy(buffer, "0");
    int *visited = malloc(BUFF_SIZE * sizeof(int));
    int visited_idx = 0;

    visited[visited_idx++] = 0;

    // for (int i = 0; i < cmds; i++) {
    //     strcpy(first_tmp, buffer);
    //     func *first_f = func_list[i];
    //     first_f->fn(first_tmp, first_f->a, first_f->b);
    //     // printf("Checking first level: %d\n", i);
    //     check_visited(visited, &visited_idx, first_tmp);
    //
    //     for (int j = 0; j < cmds; j++) {
    //         strcpy(second_tmp, first_tmp);
    //         func *second_f = func_list[j];
    //         second_f->fn(second_tmp, second_f->a, second_f->b);
    //         // printf("Checking second level: %d %d\n", i, j);
    //         check_visited(visited, &visited_idx, second_tmp);
    //
    //         for (int k = 0; k < cmds; k++) {
    //             strcpy(third_tmp, second_tmp);
    //             func *third_f = func_list[k];
    //             third_f->fn(third_tmp, third_f->a, third_f->b);
    //             // printf("Checking third level: %d %d %d\n", i, j, k);
    //             check_visited(visited, &visited_idx, third_tmp);
    //         }
    //     }
    // }

    int *check_list = malloc(MAX_NUMS * sizeof(int));
    memset(check_list, 0, MAX_NUMS * sizeof(int));

    int rounds = 0;

    for (int j = 0; j < visited_idx; j++) {
        if (rounds >= 3) {
            break;
        }
        
        // For each number in the visited list, call a command on it
        char *test = malloc(BUFF_SIZE);
        snprintf(test, sizeof(test), "%d", visited[j]);
        printf("tmp = %s\n", test);

        for (int k = 0; k < cmds; k++) {
            // Call each command
            char *tmp = malloc(BUFF_SIZE);
            strcpy(tmp, test);

            func *f = func_list[k];
            f->fn(tmp, f->a, f->b);
            
            int num = atoi(tmp);

            printf("Num: %d\n", num);
            if (num / 10000 >= 1) {
                continue;
            }

            if (num != 0 && check_list[num] == 0) {
                visited[visited_idx++] = num;
                check_list[num] = 1;
            }
        }  

        rounds++;
    }

    int sum = 0;
    for (int i = 0; i < visited_idx; i++) {
        printf("Digit: %d\n", visited[i]);
        sum += *(visited + i);
    }

    return sum;
}


int main(void) {
    // FILE *fptr = fopen("day5.txt", "r");
    FILE *fptr = fopen("test.txt", "r");
    if (fptr == NULL) {
        return -1;
    }

    // char *test = malloc(BUFF_SIZE);
    // strcpy(test, "99");
    // octal(test, 0, 0);
    // printf("Test: %s\n", test);
    // return 0;
    
    int cmds = num_cmds(fptr);
    func **list = parse(fptr, cmds);
    
    int n = num_different(list, cmds);
    printf("Distinct Sum: %d\n", n);

    return 0;
}

