#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LIGHTS 3000
int adj_arr[MAX_LIGHTS][MAX_LIGHTS] = {0};


void parse_line(int adj_arr[][MAX_LIGHTS], const char *line) {
    char *copy = strdup(line); 
    const char *delims = "-,";
    char *token = strtok(copy, delims);

    // 1. Grab the id in token
    int light_id = atoi(token);

    // 2. Grab the connections
    while (token != NULL) {
        token = strtok(NULL, delims);
        if (token != NULL) {
            int new_id = atoi(token);
            adj_arr[light_id][new_id] = 1;
            adj_arr[new_id][light_id] = 1;
        }
    }

    free(copy);
}


void find_corners(int adj_arr[][MAX_LIGHTS], int *corners) {
    int idx = 0;
    for (int i = 0; i < MAX_LIGHTS; i++) {
        int connections = 0;
        for (int j = 0; j < MAX_LIGHTS; j++) {
            if (adj_arr[i][j] == 1) {
                connections++;
            }
        }
        if (connections == 2) {
            *(corners + idx) = i;
            idx++;
        }
    }
}


int bfs(int src, int dst) {
    // 1. Iterate through row associated with start
    //      If any 1s belong to target, return level
    // 2. Otherwise, continued adding to visited array
    // 3. At the end, make a recursive call to bfs
    //      Increment the level, make the start the next value in visited, increase visited_idx
    
    int visited[MAX_LIGHTS] = { 0 };
    int distances[MAX_LIGHTS] = { 0 };
    int queue[MAX_LIGHTS];
    int parents[MAX_LIGHTS];
    int front = 0, back = 0;

    // Setup with start value
    visited[src] = 1;
    queue[back++] = src;
    distances[src] = 0;

    // BFS is not recursive, it's iterative
    while (front < back) {
        // Check if adjacent
        int curr = queue[front++];
        if (curr == dst) break;

        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (adj_arr[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                distances[i] = distances[curr] + 1;
                parents[i] = curr;
                queue[back++] = i;
            }
        }
    }

    // Check if we found the destination
    if (!visited[dst]) {
        return -1;
    }

    // Otherwise reconstruct using the parent array
    int res = 0;
    while (dst != src) {
        dst = parents[dst];
        res++;
    }
    return res;
}


int main(void) {
    FILE *fptr = fopen("day6.txt", "r");
    // FILE *fptr = fopen("test.txt", "r");
    if (fptr == NULL) {
        return -1;
    }

    char buff[256];
    while (fgets(buff, 256, fptr) != NULL) {
        buff[strcspn(buff, "\r\n")] = '\0';
        parse_line(adj_arr, buff);
    }

    int *corners = malloc(4 * sizeof(int));
    find_corners(adj_arr, corners);

    // Carry out bfs for every number, with the target as each corner
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (i == corners[0] || i == corners[1] || i == corners[2] || i == corners[3]) {
            continue;
        }

        int len1 = bfs(i, corners[0]);
        int len2 = bfs(i, corners[1]);

        if (len1 == len2 && len1 != -1) {
            int len3 = bfs(i, corners[2]);

            if (len1 == len3) {
                int len4 = bfs(i, corners[3]);

                if (len1 == len4) {
                    printf("Center: %d\n", i);
                    return 0;
                }
            }
        }
    }

    return 0;
}
