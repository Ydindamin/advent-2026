#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define BUFFER_LENGTH 48
#define INPUT_LINES 803
#define MAX_PASSES 9999
#define DEBUG_MAIN 0
#define DEBUG_PARSE_FILE 0
#define DEBUG_GET_NUMS 0
#define DEBUG_INITIAL_PLACE 0
#define DEBUG_SUCCESSIVE_PASSES 1


typedef enum Instruction {
    NONE,
    AT,
    BETWEEN,
    FROM
} Instruction;

typedef struct Point {
    bool is_placed;
    char name[8];
    Instruction instr;
    char rel_point1[8];
    char rel_point2[8];
    int rel_X;
    int rel_Y;
    int X;
    int Y;
} Point;


void initialize_blank_point(Point* target);
Instruction get_instruction_from_line(char* line);
void get_numbers_from_token(int* numbers, char* token);
Point* get_placed_point(Point** list, int to_index, char* name);
void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B);
int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len);
int make_point_list(Point** dest_list, char** src_list, int line_count, int* shovel_coords);
int point_list_pass(Point** point_list, int point_count, int* shovel_coords);


void initialize_blank_point(Point* target) {
    target->is_placed = false;
    strcpy(target->name, "\0");
    target->instr = NONE;
    strcpy(target->rel_point1, "\0");
    strcpy(target->rel_point1, "\0");
    target->rel_X = 0;
    target->rel_Y = 0;
    target->X = 0;
    target->Y = 0;
}

Instruction get_instruction_from_line(char* line) {
    char* result = strstr(line, "at");
    if (result != NULL) return AT;
    result = strstr(line, "between");
    if (result != NULL) return BETWEEN;
    result = strstr(line, "from");
    if (result != NULL) return FROM;
    printf("\nERROR: FOUND NO INSTRUCTION IN LINE: %s\n\n", line);
    return NONE;
}

void get_numbers_from_token(int* numbers, char* token) {
    char* split = strchr(token, ',');
    // int split_idx = split-token; // DEBUG
    numbers[0] = strtol(token, &split, 10);
    if (DEBUG_GET_NUMS) { printf("\t\tFOUND NUM[0]=%d\n", numbers[0]); }
    numbers[1] = strtol(split+1, NULL, 10);
    if (DEBUG_GET_NUMS) { printf("\t\tFOUND NUM[1]=%d\n", numbers[1]); }
    return;
}

Point* get_placed_point(Point** list, int to_index, char* name) {
    for (int i=0; i<to_index; i++) {
        if (strcmp(list[i]->name, name) == 0) {
            if (list[i]->is_placed)  { return list[i]; }
            return NULL;
        }
    }
    return NULL;
}

void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B) {
    midpoint_coords[0] = (int)((A->X + B->X) / 2);
    midpoint_coords[1] = (int)((A->Y + B->Y) / 2);
}

int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len) {
    if (DEBUG_PARSE_FILE) { printf("parsing file.\n"); }
    int line = 0;
    char* buffer = malloc(sizeof(char) * buffer_len);
    strncpy(buffer, "\0", 1);
    if (DEBUG_PARSE_FILE) { printf("buffer instantiated.\n"); }

    FILE* input_file = fopen(filename, "r");
    if (input_file==NULL) {
        perror("ERROR: COULD NOT OPEN INPUT FILE!\nENSURE FILENAME EXISTS IN WORKING DIRECTORY\n\n");
        free(buffer);
        return -1;
    }

    while (fgets(buffer, buffer_len, input_file) != NULL && line < max_lines) {
        dest_list[line] = malloc(sizeof(char) * (1+strlen(buffer))); // strlen(buffer) isn't n+1 because '\0' replaces trailing '\n'
        snprintf(dest_list[line], strlen(buffer), "%s", buffer);
        line++;
    }
    printf("\nCopied %d lines.\n", (line));

    free(buffer);
    return line;
}

int make_point_list(Point** dest_list, char** src_list, int line_count, int* shovel_coords) {
    int count = 0;
    int dep_count = 0; // DEBUG

    if (DEBUG_INITIAL_PLACE) { printf("enter main loop for %d iterations:\n", line_count); }
    for (int i=0; i<line_count; i++) {
        if (DEBUG_INITIAL_PLACE) { printf("\n%d:'%s'\n\tinitializing dest_list[%d]... ", i, src_list[i], i); }
        dest_list[i] = malloc(sizeof(Point));
        if (DEBUG_INITIAL_PLACE) { printf("initialized...\n"); }
        initialize_blank_point(dest_list[i]);
        dest_list[i]->instr = get_instruction_from_line(src_list[i]);
        if (DEBUG_INITIAL_PLACE) { printf("\tinstruction=%d  (0=NONE, 1=AT, 2=BETWEEN, 3=FROM)\n", dest_list[i]->instr); }

        char* token;
        token = strtok(src_list[i], " ");
        strcpy(dest_list[i]->name, token); // [NAME]
        if (DEBUG_INITIAL_PLACE) { printf("\tname='%s'\n", dest_list[i]->name); }
        int coordinates[2];
        switch (dest_list[i]->instr) {
            case AT:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'AT' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // at
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'at'\n", token); }
                token = strtok(NULL, " "); // [X,Y]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[coords]'\n", token); }
                get_numbers_from_token(coordinates, token);
                dest_list[i]->X = coordinates[0];
                dest_list[i]->Y = coordinates[1];
                if (DEBUG_INITIAL_PLACE) { printf("\tcoordinates=(%d,%d)\n", dest_list[i]->X, dest_list[i]->Y); }
                dest_list[i]->is_placed = true;
                if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                count++;
                if (DEBUG_INITIAL_PLACE) { printf("\t\tplaced_count=%d\n", count); }
                if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                    printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)!\n\n", dest_list[i]->X, dest_list[i]->Y);
                    shovel_coords[0] = dest_list[i]->X;
                    shovel_coords[1] = dest_list[i]->Y;
                    return INT_MAX;
                }
                continue;
            case BETWEEN:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'BETWEEN' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // between
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'between'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT1]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[POINT1]'\n", token); }
                strcpy(dest_list[i]->rel_point1, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point1='%s'\n", dest_list[i]->rel_point1); }
                token = strtok(NULL, " "); // and
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'and'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT2]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[POINT2]'\n", token); }
                strcpy(dest_list[i]->rel_point2, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point2='%s'\n", dest_list[i]->rel_point2); }
                Point* A = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                Point* B = get_placed_point(dest_list, i, dest_list[i]->rel_point2);
                if (A != NULL && B != NULL) {
                    if (DEBUG_INITIAL_PLACE) { printf("\tboth 'BETWEEN' points are placed!\n\tplacing new point...\n"); }
                    get_midpoint_from_points(coordinates, A, B);
                    dest_list[i]->X = coordinates[0];
                    dest_list[i]->Y = coordinates[1];
                    if (DEBUG_INITIAL_PLACE) {
                        printf("\t\tBetween %s:(%d,%d) AND %s:(%d,%d) = (%d,%d)\n", A->name, A->X, A->Y, B->name, B->X, B->Y, dest_list[i]->X, dest_list[i]->Y);
                    }
                    dest_list[i]->is_placed = true;
                    if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                    count++;
                    dep_count++; // DEBUG
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tcount=%d\n", count); }
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tdependent points placed: %d\n", dep_count); }
                    if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                        printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)!\n\n", dest_list[i]->X, dest_list[i]->Y);
                        shovel_coords[0] = dest_list[i]->X;
                        shovel_coords[1] = dest_list[i]->Y;
                        return INT_MAX;
                    }
                } else {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative points not yet placed; skipping for now...\n"); }
                }
                continue;
            case FROM:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'FROM' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // [REL_X,REL_Y]
                strcpy(dest_list[i]->rel_point1, token);
                // int bookmark = (strstr(src_list[i], token) - src_list[i]) / sizeof(char);
                if (DEBUG_INITIAL_PLACE) { printf("\tgetting numbers from '%s'\n", token); }
                get_numbers_from_token(coordinates, token);
                dest_list[i]->rel_X = coordinates[0];
                dest_list[i]->rel_Y = coordinates[1];
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_coords=(%d,%d)\n", dest_list[i]->rel_X, dest_list[i]->rel_Y); }
                token = strtok(NULL, " "); // from
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'from'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT1]
                strcpy(dest_list[i]->rel_point1, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point='%s'\n", dest_list[i]->rel_point1); }
                Point* relative = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                if (relative != NULL) {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative_point already placed..."); }
                    dest_list[i]->X = relative->X + dest_list[i]->rel_X;
                    dest_list[i]->Y = relative->Y + dest_list[i]->rel_Y;
                    if (DEBUG_INITIAL_PLACE) { printf("\tfinal_coords=(%d,%d)\n", dest_list[i]->X, dest_list[i]->Y); }
                    dest_list[i]->is_placed = true;
                    if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                    count++;
                    dep_count++; // DEBUG
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tcount=%d\n", count); }
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tdependent points placed: %d\n", dep_count); }
                    if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                        printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)!\n\n", dest_list[i]->X, dest_list[i]->Y);
                        shovel_coords[0] = dest_list[i]->X;
                        shovel_coords[1] = dest_list[i]->Y;
                        return INT_MAX;
                    }
                } else {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative point not yet placed; skipping for now...\n"); }
                }
                continue;
            default:
                printf("\nERROR: FELL THROUGH SWITCH IN MAKE_POINT_LIST: '%s", token);
                break;
        }
    }
}

int point_list_pass(Point** point_list, int point_count, int* shovel_coords) {
    int placed = 0;
    int coordinates[2] = {0, 0};

    if (DEBUG_SUCCESSIVE_PASSES) { printf("starting new pass...\n"); }
    for (int i=0; i<point_count; i++) {
        if (point_list[i]->is_placed) { continue; }
        switch (point_list[i]->instr) {
            case AT:
                printf("\nWARNING: POINT WITH 'AT' INSTR NOT MARKED AS PLACED: '%s' (i=%d)\n\n", point_list[i]->name, i);
                // TODO?
                continue;
            case BETWEEN:
                Point* A = get_placed_point(point_list, point_count, point_list[i]->rel_point1);
                Point* B = get_placed_point(point_list, point_count, point_list[i]->rel_point2);
                if (A != NULL && B != NULL) {
                    get_midpoint_from_points(coordinates, A, B);
                    point_list[i]->X = coordinates[0];
                    point_list[i]->Y = coordinates[1];
                    point_list[i]->is_placed = true;
                    placed++;
                    if (DEBUG_SUCCESSIVE_PASSES) { 
                        printf("\t\tBetween %s:(%d,%d) AND %s:(%d,%d) = (%d,%d)\n", A->name, A->X, A->Y, B->name, B->X, B->Y, point_list[i]->X, point_list[i]->Y);
                    }
                    if (strcmp(point_list[i]->name, "SHOVEL") == 0) {
                        printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)!\n\n", point_list[i]->X, point_list[i]->Y);
                        shovel_coords[0] = point_list[i]->X;
                        shovel_coords[1] = point_list[i]->Y;
                        return INT_MAX;
                    }
                }
                continue;
            case FROM:
                Point* relative = get_placed_point(point_list, point_count, point_list[i]->rel_point1);
                if (relative != NULL) {
                    point_list[i]->X = relative->X + point_list[i]->rel_X;
                    point_list[i]->Y = relative->Y + point_list[i]->rel_Y;
                    point_list[i]->is_placed = true;
                    placed++;
                    if (DEBUG_SUCCESSIVE_PASSES) { printf("\t%d, i=%d: placed new FROM point '%s' at (%d,%d)\n", placed, i, point_list[i]->name, point_list[i]->X, point_list[i]->Y); }
                    if (strcmp(point_list[i]->name, "SHOVEL") == 0) {
                        printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)!\n\n", point_list[i]->X, point_list[i]->Y);
                        shovel_coords[0] = point_list[i]->X;
                        shovel_coords[1] = point_list[i]->Y;
                        return INT_MAX;
                    }
                }
                continue;
            default:
                printf("\nERROR: FELL THROUGH SWITCH IN POINT_LIST_PASS[%d]: instr=%d\n\n", i, point_list[i]->instr);
                break;
        }
    }

    return placed;
}



int main() {
    if (DEBUG_MAIN) { printf("\nenter main.\n"); }
    char** instructions_list = malloc(sizeof(char*) * INPUT_LINES);
    if (DEBUG_MAIN) { printf("instantiated list.\n"); }
    int num_lines = parse_file_lines(instructions_list, INPUT_FILENAME, INPUT_LINES, BUFFER_LENGTH);
    if (DEBUG_MAIN) { printf("parsed %d lines from file.\n", num_lines+1); }
    if (num_lines < 1)  {
        printf("ERROR: NUM_LINES<1.\n\n");
        free(instructions_list);
        return num_lines;
    }
    
    if (DEBUG_MAIN) { printf("allocating point list...\n"); }
    Point** point_list = malloc(sizeof(Point*) * num_lines);
    if (DEBUG_MAIN) { printf("building point list...\n"); }
    int shovel_coords[2] = {0, 0};
    int points_placed = make_point_list(point_list, instructions_list, num_lines, shovel_coords);
    printf("\nFinished. Placed %d points on initial pass.\n", points_placed); // DEBUG

    for (int i=0; i<num_lines; i++)  { free(instructions_list[i]); }
    if (DEBUG_MAIN) { printf("freed instructions_list lines...\n"); }
    free(instructions_list);
    if (DEBUG_MAIN) { printf("freed instructions_list...\n"); }

    int pass = 0;
    while (pass++ < MAX_PASSES && points_placed > 0) {
        points_placed = point_list_pass(point_list, num_lines, shovel_coords);
        if (DEBUG_SUCCESSIVE_PASSES) { printf("pass %d: placed %d points.\n", pass, points_placed); }
    }
    if (DEBUG_SUCCESSIVE_PASSES) {
        int unplaced = 0;
        for (int i=0; i<num_lines; i++) {
            if (!point_list[i]->is_placed) { unplaced++; }
        }
        printf("\nTOTAL OF %d POINTS STILL NOT PLACED...\n\n", unplaced);
    }


    for (int i=0; i<num_lines; i++)  { free(point_list[i]); }
    if (DEBUG_MAIN) { printf("freed point_list items...\n"); }
    free(point_list);
    if (DEBUG_MAIN) { printf("freed point_list...\n"); }
    return 0;
}