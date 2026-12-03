#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ELTS 6

typedef enum {
    RED    = 1,
    ORANGE = 2, 
    YELLOW = 3, 
    GREEN  = 4,
    BLUE   = 5,
    VIOLET = 6
} color;

int color_arr[6] = { 'r', 'o', 'y', 'g', 'b', 'v' };
int color_counts[6] = { 0 };


long distance(color start, color finish) {
    if (start == finish) {
        return ELTS;
    }
    else if (start > finish) {
        return ((ELTS - start) + finish);
    }
    else {
        return (finish - start);
    }
} 


void part_one(FILE *fptr, int *num_chars, int *start_idx) {
    long total_distance = 0;
    color start = RED;
    color finish;

    int c;
    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n' || c == '\r') {
            continue;
        }

        // Get start letter for part 2
        if (*num_chars == 0) {
            for (int i = 0; i < ELTS; i++) {
                if ((char)c == color_arr[i]) {
                    *start_idx = i;
                }
            }
        }

        // putchar(c);
        switch ((char)c) {
            case 'r':
                finish = RED;
                color_counts[0]++;
                break;
            case 'o':
                finish = ORANGE;
                color_counts[1]++;
                break;
            case 'y':
                finish = YELLOW;
                color_counts[2]++;
                break;
            case 'g':
                finish = GREEN;
                color_counts[3]++;
                break;
            case 'b':
                finish = BLUE;
                color_counts[4]++;
                break;
            case 'v':
                finish = VIOLET;
                color_counts[5]++;
                break;
        }

        total_distance += distance(start, finish);
        start = finish;
        *num_chars += 1;
    }

    printf("Distance: %ld\n", total_distance);
}


void add_chars(char *res, int c, int count, int idx, int* offset) {
    for (int i = 0; i < count; i++) {
        *(res + i + *offset) = c;
        color_counts[idx]--;
    }
    *offset += count;
}


void part_two(int start, int len) {
    char res[len+1];
    res[len] = '\x00';
    int zeroed = 0;
    int num_added = 0;

    while (ELTS - zeroed != 0) {
        if (color_counts[start] == 0) {
            zeroed++;
        }
        else {
            add_chars(res, color_arr[start], color_counts[start], start, &num_added);
            zeroed++; 
        }
        start--;

        // Reset start if it goes too low
        if (start < 0) {
            start = ELTS - 1;
        }
    }

    // Open a file to give to part one
    FILE *temp = fopen("temp.txt", "w+");
    if (temp == NULL) {
        return;
    }

    fputs(res, temp);
    rewind(temp);

    part_one(temp, &start, &len);
}


int main(void) {
    FILE *fptr = fopen("day2.txt", "r");
    // FILE *fptr = fopen("test.txt", "r");
    if (!fptr) {
        return -1;
    }

    int start = 0;
    int chars = 0;

    part_one(fptr, &chars, &start);
    part_two(start, chars);

    return 0;
}
