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


int num_squares(int *arr) {
    int squares = 0;
    int total = max_rows * max_cols;

    for (int i = 0; i < total; i++) {
        int row = i / max_cols;
        int col = i % max_cols;
        int checkpoint = col+1;
        
        if (*(arr + (row * max_cols + col)) == 0) {
            continue;
        }

        for (int j = 0; j < max_cols; j++) {
            while (checkpoint < max_cols) {
                squares += check_square(row, col, arr, &checkpoint);
                checkpoint++;
            }
        }
    }
    return squares;
}


int main(void) {
    FILE *fptr = fopen("day3.txt", "r");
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

