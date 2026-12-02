#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define MAXBUFF 10


typedef struct item {
    long long id;
    long long count;
    struct item *next;
} item;

item *init_item(int id) {
    item *i = malloc(sizeof(item));
    i->id = id;
    i->count = 1;
    i->next = NULL;
    return i;
}

item *base = NULL;


long long find_maxes() {
    item *placeholder = malloc(sizeof(item));
    placeholder->id = -1;
    placeholder->count = 0;
    placeholder->next = NULL;

    item **maxes = malloc(4 * sizeof(item*));
    maxes[0] = placeholder;
    maxes[1] = placeholder;
    maxes[2] = placeholder;

    item *ptr = base;
    while (ptr != NULL) {
        int c = ptr->count;
        if (c > maxes[0]->count) {
            maxes[2] = maxes[1];
            maxes[1] = maxes[0];
            maxes[0] = ptr;
        }
        else if (c > maxes[1]->count) {
            maxes[2] = maxes[1];
            maxes[1] = ptr;
        }
        else if (c > maxes[2]->count) {
            maxes[2] = ptr;
        }

        if (ptr->next != NULL) {
            ptr = ptr->next;
        }
        else {
            break;
        }
    }

    printf("Max 1: %lld, Max 2: %lld, Max 3: %lld\n",
            maxes[0]->count, maxes[1]->count, maxes[2]->count);
    return maxes[0]->id * maxes[1]->id * maxes[2]->id;
}


long long find_lowest() {
    item *placeholder = malloc(sizeof(item));
    placeholder->id = -1;
    placeholder->count = INFINITY;
    placeholder->next = NULL;

    item **mins = malloc(4 * sizeof(item*));
    mins[0] = placeholder;
    mins[1] = placeholder;
    mins[2] = placeholder;

    item *ptr = base;
    while (ptr != NULL) {
        int c = ptr->count;
        if (c < mins[2]->count) {
            mins[0] = mins[1];
            mins[1] = mins[2];
            mins[2] = ptr;
        }
        else if (c < mins[1]->count) {
            mins[0] = mins[1];
            mins[1] = ptr;
        }
        else if (c < mins[2]->count) {
            mins[0] = ptr;
        }

        if (ptr->next != NULL) {
            ptr = ptr->next;
        }
        else {
            break;
        }
    }

    printf("Min 1: %lld, Min 2: %lld, Min 3: %lld\n",
            mins[0]->count, mins[1]->count, mins[2]->count);
    return mins[0]->id * mins[1]->id * mins[2]->id;
}


int main(void) {
    FILE *fptr = fopen("day1.txt", "r");
    if (!fptr) {
        return -1;
    }

    char buff[MAXBUFF] = { 0 };
    while (fgets(buff, MAXBUFF, fptr) != NULL) {
        // Convert string to number
        long long num;
        sscanf(buff, "%lld", &num);
        printf("ID: %lld\n", num);

        if (base == NULL) {
            printf("Creating base\n");
            base = malloc(sizeof(item*));
            base = init_item(num);
            continue;
        }

        // Check existing values
        int found = 0;
        item *current = base;
        while (current != NULL) {
            // If existing, increment count
            if (current->id == num) {
                printf("ID Found\n");
                current->count++;
                found = 1;
                break;
            }

            // Advance or break
            if (current->next != NULL) {
                printf("Advancing pointer\n");
                current = current->next;
            }
            else {
                printf("Breaking\n");
                break;
            }
        }

        if (!found) {
            // Create a new node
            printf("Creating a new node\n");
            item *new_item = malloc(sizeof(item*));
            new_item = init_item(num);
            current->next = new_item;
        }
    }
    
    long product = find_maxes();
    printf("Product: %ld\n", product);

    long minimum = find_lowest();
    printf("Lowest Product: %ld\n", minimum);


    return 0;
}
