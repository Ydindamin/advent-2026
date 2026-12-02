#include <stdlib.h>
#include <stdio.h>
#include <string.h>


int main() {

    char buffer[1000];
    char* waypoint_string;
    char waypoint_pattern[6] = "roygbv";

    FILE *input_file = fopen("input.txt", "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' exists in working directory.");
        return 1;
    }

    // input file is a single line of text; only need one fgets() call
    fgets(buffer, sizeof(buffer), input_file);
    fclose(input_file);

    waypoint_string = malloc(sizeof(char) * strlen(buffer));
    strcpy(waypoint_string, buffer);
    // free(buffer);

    int step_distance = 0;
    int total_distance = 0;
    // printf("length=%d:\n%s\n\n", strlen(waypoint_string), waypoint_string);
    for (int i=0; i<strlen(waypoint_string); i++) {
        step_distance = 1;  // always have to move at least one space
        while (waypoint_pattern[(total_distance+step_distance)%6] != waypoint_string[i]) {
            step_distance++;
        }
        total_distance += step_distance;
        printf("Waypoint %d: found %c after %d steps. Total steps: %d\n", i, waypoint_string[i], step_distance, total_distance);
    }

    printf("\nPART ONE: TOTAL DISTANCE TRAVELLED = %d\n", total_distance);

    free(waypoint_string);
}