#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define INPUT_LINES 1570
#define MAX_NEIGHBORS 4
#define BUFFER_LENGTH 32


typedef struct Light {
    int ID;
    int dist_from_nearest_corner;
    int* neighbors_IDs[MAX_NEIGHBORS];
    struct Light* prev;
    struct Light** next;
    struct Light* neighbors[MAX_NEIGHBORS];
} Light;

int parse_file(char** input, char* filename, int max_lines, int buffer_length) { 
    char* buffer = malloc(sizeof(char) * buffer_length);
    FILE* input_file = fopen(filename, "r");
    if (input_file==NULL) {
        perror("ERROR: COULD NOT OPEN INPUT FILE!\nENSURE FILENAME EXISTS IN WORKING DIRECTORY\n\n");
        free(buffer);
        return -1;
    }

    int line = 0;
    while (fgets(buffer, buffer_length, input_file) != NULL && line < max_lines) {
        input[line] = malloc(sizeof(char) * (strlen(buffer))); // strlen(buffer) includes '\n' that will become '\0'
        strcpy(input[line], buffer);
        snprintf(input[line], strlen(buffer), "%s", buffer);
        line++;
    }
    printf("\nCopied %d lines.\n", (line+1));

    free(buffer);
    fclose(input_file);
    return line;
}

int join_Lights(Light* A, Light* B) {
    int connections_made = 0;
    bool already_connected = false;
    // try to connect A to B
    for (int i=0; i<MAX_NEIGHBORS; i++) {
        if (A->neighbors[i] == B) {
            already_connected = true;
            break;
        }
    }
    if (!already_connected) {
        for (int i=0; i<MAX_NEIGHBORS; i++) {
            if (A->neighbors[i] == NULL) {
                A->neighbors[i] = B;
                connections_made++;
                break;
            }
            printf("\nERROR: TRIED TO CONNECT ID %d TO %d BUT NO FREE NEIGHBORS!\n\n", A->ID, B->ID);
        }
    }
    // try to connect B to A
    already_connected = false;
    for (int i=0; i<MAX_NEIGHBORS; i++) {
        if (B->neighbors[i] == A) {
            already_connected = true;
            break;
        }
    }
    if (!already_connected) {
        for (int i=0; i<MAX_NEIGHBORS; i++) {
            if (B->neighbors[i] == NULL) {
                B->neighbors[i] = A;
                connections_made++;
                break;
            }
            printf("\nERROR: TRIED TO CONNECT ID %d TO %d BUT NO FREE NEIGHBORS!\n\n", B->ID, A->ID);
        }
    }
    return connections_made;
}

Light* get_last_Light(Light* root) {
    Light* current = root;
    while (current->next != NULL) {
        current = current->next;
    }
    return current;
}

Light* get_Light_by_ID(Light* root, int target_ID) {
    Light* current = root;
    while (current != NULL) {
        if (current->ID == target_ID)  return current;
        current = current->next;
    }
    return NULL;
}

// void initialize_Light(Light* self, int** input_numbers, int ID_idx) {
//     self->ID = input_numbers[ID_idx][0];
//     for (int i=1; i<(MAX_NEIGHBORS+1); i++) {
//         if (input_numbers[ID_idx][i] == -1)  self->neighbors[i-1] = NULL;
//         else  self->neighbors[i-1] = input_numbers[ID_idx][i];
//     }
// }



int main() {   
    char** ID_lines = malloc(sizeof(char*) * INPUT_LINES);
    int num_lines = parse_file(ID_lines, INPUT_FILENAME, INPUT_LINES, BUFFER_LENGTH);

    // DEBUG:
    // printf("printout:\n");
    // for (int i=0; i<num_lines; i++) {
    //     printf("%d: %s\n", i, ID_lines[i]);
    // }

    // int highest_ID = 0; // DEBUG
    Light** light_list = malloc(sizeof(Light*) * num_lines);
    Light* Light_0 = NULL;
    // int** input_numbers = malloc(sizeof(int*) * num_lines);
    for (int i=0; i<num_lines; i++) {
        // input_numbers[i] = malloc(sizeof(int) * (MAX_NEIGHBORS+1));
        light_list[i] = malloc(sizeof(Light));
        if (i==0)  Light_0 = light_list[0];
        else  light_list[i]->prev = get_last_Light(Light_0);
        light_list[i]->next = NULL;
        for (int j=0; j<MAX_NEIGHBORS; j++)  light_list[i]->neighbors[j] = NULL;
        char* token = strtok(ID_lines[i], "-,");
        light_list[i]->ID = atoi(token);
        int j = 0;
        token = strtok(NULL, ",-");
        while (token != NULL) {
            light_list[i]->neighbors_IDs[j] = atoi(token);
            token = strtok(NULL, ",-");
            j++;
        }
        while (j<MAX_NEIGHBORS) {
            light_list[i]->neighbors_IDs[j] = -1;
            j++;
        }

        // for (int j=0; j<(MAX_NEIGHBORS+1); j++)  input_numbers[i][j] = -1;
        // char* token = strtok(ID_lines[i], "-,");
        // int j = 0;
        // printf("i=%d\n", i);
        // while (token != NULL) {
        //     printf("\tj=%d", j);
        //     printf("\ttoken='%s'", token);
        //     input_numbers[i][j] = atoi(token);
        //     printf("\tnumber=%d\n", input_numbers[i][j]);
        //     token = strtok(NULL, ",-");
        //     j++;
        // }
        // free(ID_lines[i]);
        // printf("ID_lines[%d] freed.\n", i); // DEBUG
        // if (input_numbers[i][0] > highest_ID)  highest_ID = input_numbers[i][0]; // DEBUG
    }



    // for (int i=0; i<num_lines; i++) {
    //     printf("%d:[id=%d]", i, input_numbers[i][0]);
    //     for (int j=1; j<LINE_LENGTH; j++) {
    //         if (input_numbers[i][j] >= 0)  printf(" %d", input_numbers[i][j]);
    //     }
    //     printf("\n");
    // }

    // printf("highest_ID=%d\n", highest_ID); // DEBUG
    for (int i=0; i<num_lines; i++) {
        // printf("%d='%s'\n", i, ID_lines[i]); // DEBUG
        free(ID_lines[i]);
        // printf("ID_lines[%d] freed.\n", i); // DEBUG
    }
    free(ID_lines);
}