#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BUFF 256


int num_distinct(int *arr, int len) {
    int res = 0;
    int new_arr_idx = 0;
    int *new_arr = malloc(len * sizeof(int));

    for (int i = 0; i < len; i++) {
        int val = *(arr + i);
        int found = 0;

        for (int j = 0; j < len; j++) {
            if (*(new_arr + j) == val) {
                found = 1;
                break;
            }
        }

        if (!found && (char)val != '?') {
            res++;
            *(new_arr + new_arr_idx) = val;
            new_arr_idx++;
        }
    }

    free(new_arr);
    return res;
}


int min_inst(int *arr, int len) {
    int min = num_distinct(arr, len);

    // In case of all ? or 1 letter
    if (min == 0 || min == 1) return 1;

    // We want to check every possible window-size (min -> len)
    while (min <= len) {
        // To do this we need to check every spot starting from the back
        int error_found = 0;
        for (int i = len-1; i >= 0; i--) {
            // Skip question marks
            if ((char)*(arr + i) == '?') {
                continue;
            }

            // And for each spot, we need to traverse back by min_amount
            for (int j = i; j >= 0; j -= min) {
                // At each spot, check if the letter is the same or a question mark
                if (*(arr + j) != *(arr + i) && (char)*(arr + j) != '?') {
                    error_found = 1;
                    break;
                }
            }

            if (error_found == 1) break;
        }
        
        // No error, return minimum
        if (error_found == 0) return min;

        // Error, adjust window try again
        min++;
    }

    return 0;
}


void parse_full(FILE *fptr, int *arr) {
    rewind(fptr);
    char buff[BUFF];
    int arr_idx = 0;

    while (fgets(buff, BUFF, fptr) != NULL) {
        buff[strcspn(buff, "\r\n")] = '\0';
        int len = strlen(buff);
        
        int c;
        for (int i = 0; i < len; i++) {
            arr[arr_idx++] = *(buff + i);
        }
    }

    return;
}


int main(void) {
    FILE *fptr = fopen("day4.txt", "r");
    // FILE *fptr = fopen("test.txt", "/r");
    if (fptr == NULL) {
        return -1;
    }
    int total_inst = 0;
    int nums_count = 0;

    char buff[BUFF];
    while (fgets(buff, BUFF, fptr) != NULL) {
        buff[strcspn(buff, "\r\n")] = '\0';
        int len = strlen(buff);
        int *arr = malloc(len * sizeof(int));

        int c;
        for (int i = 0; i < len; i++) {
            *(arr + i) = (char)(*(buff + i));
            nums_count++;
        } 

        total_inst += min_inst(arr, len);
        free(arr);
    }
    
    // Part 2: Create full barcode
    int *full_barcode = malloc(nums_count * sizeof(int));
    parse_full(fptr, full_barcode);
    int part_two_total_inst = min_inst(full_barcode, nums_count);

    printf("Total Instructions: %d\n", total_inst);
    printf("Total Instructions (Part 2): %d\n", part_two_total_inst);

    return 0;
}

