#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXSIZE 100000

int max_cols = 0;
int max_rows = 0;

void get_bounds(FILE *f) {
    rewind(f);
    char buff[MAXSIZE];
    while (fgets(buff, MAXSIZE, f) != NULL) {
        max_rows++;
    }

    rewind(f);

    int c;
    while ((c = fgetc(f)) != '\n') {
        max_cols++;
    }
}

void parse_text(FILE *f, int **arr) {
    int c;
    int idx = 0;

    while ((c = fgetc(f)) != EOF) {
        if (c == '\n' || c == '\r') {
            continue;
        }

        if ((char)c == '.') {
            (*arr)[idx++] = 0;
        }
        else if ((char)c == '#') {
            (*arr)[idx++] = 1;
        }
        else {
            continue;
        }
    }
}


int check_square(int r, int c, int *arr, int *c_checkpoint) {
    int corner = 0;
    
    // Iterate right, find the top right
    while (*c_checkpoint < max_cols) {
        if (*(arr + (r * max_cols + *c_checkpoint)) == 1) {
            corner = *c_checkpoint;
            break;
        }
        (*c_checkpoint)++;
    }

    // Check if we have another corner
    if (corner == 0) {
        return 0;
    }

    // Check bottom right
    int side_length = *c_checkpoint - c;
    if (*(arr + ((r+side_length) * max_cols + *c_checkpoint)) == 0) {
        return 0;
    }
    
    // Now we have bottom right, check bottom left
    if (*(arr + ((r+side_length) * max_cols + c)) == 1) {
        return 1;
    }
    else {
        return 0;
    }
}


int bounds_check(int r, int c) {
    return (r >= 0 && r < max_rows && c >= 0 && c < max_cols) ? 1 : 0;
}


int check_diagonal(int r, int c, int *arr, int *r_checkpoint, int *c_checkpoint) {
    int corner = 0;

    // Iterate down and to the right
    while (*r_checkpoint < max_rows) {
        while (*c_checkpoint < max_cols) {
            if (*(arr + (*r_checkpoint * max_cols + *c_checkpoint)) == 1) {
                corner = *c_checkpoint;
                break;
            }
            (*c_checkpoint)++;
        }
        if (corner != 0) break;
        (*r_checkpoint)++;
        *c_checkpoint = c+1;
    }

    if (corner == 0) {
        *c_checkpoint = max_cols;
        return 0;
    }

    //  Use first find to calculate delta_r and delta_c
    int delta_r = *r_checkpoint - r;
    int delta_c = *c_checkpoint - c;

    // Check for bottom right and bottom left with these numbers
    int btright_r = *r_checkpoint + delta_c;
    int btright_c = *c_checkpoint - delta_r;
    if (!bounds_check(btright_r, btright_c) || *(arr + (btright_r * max_cols + btright_c)) == 0) {
        return 0;
    }

    int btleft_r = btright_r - delta_r;
    int btleft_c = btright_c - delta_c;
    if (!bounds_check(btleft_r, btleft_c) ||
        *(arr + (btleft_r * max_cols + btleft_c)) == 0) {
        return 0;
    }

    return 1;
}


int num_squares(int *arr) {
    int squares = 0;
    int total = max_rows * max_cols;

    for (int i = 0; i < total; i++) {
        int row = i / max_cols;
        int col = i % max_cols;
        int checkpoint = col+1;

        // For part 2: diagonals
        int r_checkpoint = row+1;
        int c_checkpoint = col+1;
        
        if (*(arr + (row * max_cols + col)) == 0) {
            continue;
        }

        // Part 1: Normal squares
        for (int j = 0; j < max_cols; j++) {
            while (checkpoint < max_cols) {
                squares += check_square(row, col, arr, &checkpoint);
                checkpoint++;
            }
        }

        // Part 2: Diagonal squares
        for (int k = 0; k < max_rows; k++) {
            while (r_checkpoint < max_rows) {
                while (c_checkpoint < max_cols) {
                    squares += check_diagonal(row, col, arr, &r_checkpoint, &c_checkpoint);
                    c_checkpoint++;
                }
                c_checkpoint = col+1;
                r_checkpoint++;
            }
        }
    }
    return squares;
}


int main(void) {
    FILE *fptr = fopen("day3.txt", "r");
    // FILE *fptr = fopen("test.txt", "r");
    if (fptr == NULL) {
        return -1;
    }

    int *arr = malloc(MAXSIZE * sizeof(int));
    parse_text(fptr, &arr);
    get_bounds(fptr);

    int test = num_squares(arr);
    printf("Squares: %d\n", test);
    
    return 0;
}

