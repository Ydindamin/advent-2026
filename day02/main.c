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
    for (int i=0; i<strlen(waypoint_string); i++) {
        step_distance = 1;  // always have to move at least one space
        while (waypoint_pattern[(total_distance+step_distance)%6] != waypoint_string[i]) {
            step_distance++;
        }
        total_distance += step_distance;
        printf("Waypoint %d: found %c after %d steps. Total steps: %d\n", i, waypoint_string[i], step_distance, total_distance);
    }

    printf("\nPART ONE: TOTAL STEPS TAKEN = %d\n\n", total_distance);

    char* ordered_waypoint_string = malloc(sizeof(waypoint_string));
    int counts[6] = {0, 0, 0, 0, 0, 0};
    // counting occurrences of "rvbgyo", respectively (longest path: start with r, then work backward)

    for (int i=0; i<strlen(waypoint_string); i++) {
        switch (waypoint_string[i]) {
            case 'r':
                counts[0]++;
                break;
            case 'v':
                counts[1]++;
                break;
            case 'b':
                counts[2]++;
                break;
            case 'g':
                counts[3]++;
                break;
            case 'y':
                counts[4]++;
                break;
            case 'o':
                counts[5]++;
                break;
        }
    }
    step_distance = 0;
    for (int i=0; i<6; i++) {
        for (int j=0; j<counts[i]; j++) {
            switch (i) {
                case 0:
                    ordered_waypoint_string[step_distance] = 'r';
                    step_distance++;
                    break;
                case 1:
                    ordered_waypoint_string[step_distance] = 'v';
                    step_distance++;
                    break;
                case 2:
                    ordered_waypoint_string[step_distance] = 'b';
                    step_distance++;
                    break;
                case 3:
                    ordered_waypoint_string[step_distance] = 'g';
                    step_distance++;
                    break;
                case 4:
                    ordered_waypoint_string[step_distance] = 'y';
                    step_distance++;
                    break;
                case 5:
                    ordered_waypoint_string[step_distance] = 'o';
                    step_distance++;
                    break;
            }
        }
    }

    step_distance = 0;
    total_distance = 0;
    for (int i=0; i<strlen(ordered_waypoint_string); i++) {
        step_distance = 1;  // always have to move at least one space
        while (waypoint_pattern[(total_distance+step_distance)%6] != ordered_waypoint_string[i]) {
            step_distance++;
        }
        total_distance += step_distance;
        printf("Waypoint %d: found %c after %d steps. Total steps: %d\n", i, ordered_waypoint_string[i], step_distance, total_distance);
    }

    printf("\nPART TWO: TOTAL STEPS TAKEN = %d\n", total_distance);

    free(waypoint_string);
    free(ordered_waypoint_string);
}