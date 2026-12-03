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


int main(void) {
    FILE *fptr = fopen("day2.txt", "r");
    if (!fptr) {
        return -1;
    }

    long total_distance = 0;
    color start = RED;
    color finish;

    int c;
    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n' || c == '\r') {
            continue;
        }

        // putchar(c);
        switch ((char)c) {
            case 'r':
                finish = RED;
                break;
            case 'o':
                finish = ORANGE;
                break;
            case 'y':
                finish = YELLOW;
                break;
            case 'g':
                finish = GREEN;
                break;
            case 'b':
                finish = BLUE;
                break;
            case 'v':
                finish = VIOLET;
                break;
        }

        total_distance += distance(start, finish);
        start = finish;
    }

    printf("Distance: %ld\n", total_distance);
    return 0;
}
