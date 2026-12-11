#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define INPUT_LINES 1570
#define MAX_NEIGHBORS 4
#define BUFFER_LENGTH 32

#define DEEP_INI_DEBUG 1

typedef struct Light {
    int ID;
    int dist_from_nearest_corner;
    int neighbors_IDs[MAX_NEIGHBORS];
    struct Light* prev;
    struct Light* next;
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

// Light* create_root_with_ID(Light* root, int new_ID) {
//     root->ID = new_ID;
//     root->next = NULL;
//     root->prev = NULL;
//     for (int i=0; i<MAX_NEIGHBORS; i++) {
//         root->neighbors[i] = NULL;
//         root->neighbors_IDs[i] = -1;
//     }
//     root->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
//     printf("\troot created: ID=%d, address=%u\n", root->ID, root);
// }

// Light* new_light_with_ID(Light* root, int new_ID) {
//     Light* self = malloc(sizeof(Light));
//     self->ID = new_ID;
//     self->next = NULL;
//     self->prev = get_last_Light(root);
//     self->prev->next = self;
//     for (int i=0; i<MAX_NEIGHBORS; i++) {
//         root->neighbors[i] = NULL;
//         root->neighbors_IDs[i] = -1;
//     }
//     root->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
//     return self;
// }

Light* get_last_Light(Light* root) {
    Light* current = root;
    printf("\t\tgetting last light. ");
    while (current->next != NULL) {
        printf(". ");
        current = current->next;
    }
    printf("Found!\n");
    return current;
}

Light* get_Light_by_ID(Light* root, int target_ID) {
    Light* current = root;
    printf("\tgetting light with ID=%d. ", target_ID);
    while (current != NULL) {
        if (current->ID == target_ID) {
            printf("got light with ID=%d (target=%d)\n", current->ID, target_ID);
            return current;
        }
        printf(". ");
        current = current->next;
    }
    printf("could not get light with target_ID=%d\n", target_ID);
    return NULL;
}

Light* blank_light_with_ID(Light* root, int target_ID) {
    Light* self = get_Light_by_ID(root, target_ID);
    if (self == NULL) {
        self = malloc(sizeof(Light));
    }
    self->ID = target_ID;
    self->next = NULL;
    self->prev = get_last_Light(root);
    self->prev->next = self;
    for (int i=1; i<MAX_NEIGHBORS; i++) {
        self->neighbors_IDs[i-1] = -1;
        self->neighbors[i-1] = NULL;
    }
    root->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
    return self;
}

Light* create_root_with_line(Light* root, int* line) {
    root->ID = line[0];
    root->next = NULL;
    root->prev = NULL;
    for (int i=1; i<MAX_NEIGHBORS; i++) {
        root->neighbors_IDs[i-1] = line[i];
        root->neighbors[i-1] = blank_light_with_ID(root, line[i]);
    }
    root->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
    printf("\troot created: ID=%d, address=%u\n", root->ID, root);
}

Light* new_light_with_line(Light* root, int* line) {
    Light* self = get_Light_by_ID(root, line[0]);
    if (self == NULL) {
        self = malloc(sizeof(Light));
    }
    self->ID = line[0];
    self->next = NULL;
    self->prev = get_last_Light(root);
    self->prev->next = self;
    for (int i=1; i<MAX_NEIGHBORS; i++) {
        self->neighbors_IDs[i-1] = line[i];
        self->neighbors[i-1] = get_Light_by_ID(root, line[i]);
        if (self->neighbors_IDs[i-1] != -1 && self->neighbors[i-1] == NULL) {
            self->neighbors[i-1] = blank_light_with_ID(root, self->neighbors_IDs[i-1]);
        }
        join_Lights(self, self->neighbors[i-1]);
    }
    root->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
    return self;
}


// Light* new_Light_with_ID(Light* root, int new_ID) {
//     printf("\n\tNew light ID=%d\n", new_ID);
//     Light* new_light = get_Light_by_ID(root, new_ID);
//     if (new_light != NULL) {
//         printf("\tlight with ID=%d already exists!\n", new_ID);
//         return new_light;
//     }
//     printf("\tcreating new light with ID=%d...\n", new_ID);
//     new_light = malloc(sizeof(Light));
//     printf("\tsetting ID...\n");
//     new_light->ID = new_ID;
//     printf("\tfinding end of list...\n");
//     Light* oldlast = get_last_Light(root);
//     printf("\tconnecting up from last...\n");
//     oldlast->next = new_light;
//     printf("\tconnecting back to last...\n");
//     new_light->prev = oldlast;
//     printf("\tinitializing neighbors...\n\t\t");
//     for (int i=0; i<MAX_NEIGHBORS; i++) {
//         printf("%d ", i);
//         new_light->neighbors[i] = NULL;
//         new_light->neighbors_IDs[i] = -1;
//     }
//     printf("\n\tsetting dist...\n");
//     new_light->dist_from_nearest_corner = 9999; // arbitrary int much larger than number of IDs
//     printf("\tDone!\n");
// }

// void branch(Light* root, int branching_ID) {
//     Light* self = get_Light_by_ID(root, branching_ID);
//     if (self == NULL) {
//         self = new_light_with_ID(root, branching_ID);
//     }
//     for (int i=0; i<MAX_NEIGHBORS; i++) {
//         Light* this_neighbor = get_Light_by_ID(root, )
//         if ()
//     }
// }

// int make_all_connections(Light* root, Light* current, const int level) {
//     int current_level = level;
//     int new_level = -1;
//     for (int i=0; i<MAX_NEIGHBORS; i++) {
//         if (current->neighbors[i] == NULL && current->neighbors_IDs[i] != -1) {
//             Light* target = get_Light_by_ID(root, current->neighbors_IDs[i]);
//             join_Lights(current, target);
//             new_level = make_all_connections(root, target, current_level+1);
//             if (new_level > current_level) { current_level = new_level; }
//         }
//     }
// }



int main() {   
    char** ID_lines = malloc(sizeof(char*) * INPUT_LINES);
    int num_lines = parse_file(ID_lines, INPUT_FILENAME, INPUT_LINES, BUFFER_LENGTH);
    int** lights_list = malloc(sizeof(int*) * num_lines);
    Light* root_Light = malloc(sizeof(Light));

    // parse all numbers
    for (int i=0; i<num_lines; i++) {
        if (DEEP_INI_DEBUG) { printf("i=%d\n", i); }
        lights_list[i] = malloc(sizeof(int) * (1+MAX_NEIGHBORS));
        char* token = strtok(ID_lines[i], "-,");
        int j=0;
        lights_list[i][j] = atoi(token);
        if (DEEP_INI_DEBUG) { printf("\t[%d][%d]=%d\n", i, j, lights_list[i][j]); }
        token = strtok(NULL, ",-");
        while (token != NULL) {
            j++;
            lights_list[i][j] = atoi(token);
            token = strtok(NULL, ",-");
            if (DEEP_INI_DEBUG) { printf("\t[%d][%d]=%d\n", i, j, lights_list[i][j]); }
        }
        while (j<MAX_NEIGHBORS) {
            j++;
            lights_list[i][j] = -1;
            if (DEEP_INI_DEBUG) { printf("\t[%d][%d]=%d\n", i, j, lights_list[i][j]); }
        }
        // create node
        Light* this_node;
        if (i==0) {
            this_node = create_root_with_line(root_Light, lights_list[i]);
        } else {
            this_node = get_Light_by_ID(root_Light, lights_list[i][0]);
            if (this_node == NULL) {
                this_node = new_light_with_line(root_Light, lights_list[i]);
            }
            
        }
        j=0;
        while (j<MAX_NEIGHBORS) {
            join_Lights(this_node, this_node->neighbors[j]); // TODO: is this going to leave breaks?
            j++;
        }
        
    }

    // initialize all Lights
    // Light** light_list = malloc(sizeof(Light*) * num_lines);
    // Light* root_Light;// = malloc(sizeof(Light));


    // for (int i=0; i<num_lines; i++) {
    //     if (DEEP_INI_DEBUG) { printf("i:%d\n", i); }
    //     int numbers[5]; // numbers contained on parsed input line, starting with node ID
    //     char* token = strtok(ID_lines[i], "-,");
    //     if (DEEP_INI_DEBUG) { printf("\tID '%s' read...\n", token); }
    //     numbers[0] = atoi(token);
    //     if (DEEP_INI_DEBUG) { printf("\tID '%d' parsed...\n", numbers[0]); }

    //     int j = 1;
    //     token = strtok(NULL, ",-");
    //     while (token != NULL) {
    //         numbers[j] = atoi(token);
    //         if (DEEP_INI_DEBUG) { printf("\t\ttoken='%s'\tnumbers[%d]=%d\n", token, j, numbers[j]); }
    //         token = strtok(NULL, ",-");
    //         j++;
    //     }
    //     if (DEEP_INI_DEBUG) { printf("\t\ttoken=NULL at j=%d\n", j); }
    //     while (j<MAX_NEIGHBORS+1) {
    //         numbers[j] = -1;
    //         if (DEEP_INI_DEBUG) { printf("\t\tnumbers[%d] empty: set to %d\n", j, numbers[j]); }
    //         j++;
    //     }

    //     Light* new_light;
    //     if (i==0) {
    //         if (DEEP_INI_DEBUG) { printf("\tcreating root with ID %d\n", numbers[0]); }
    //         create_root_with_ID(root_Light, numbers[0]);
    //         new_light = root_Light;
    //     } else {
    //         if (get_Light_by_ID == NULL) {
    //             if (DEEP_INI_DEBUG) { printf("\tcreating new light with ID %d\n", numbers[0]); }
    //             new_light = malloc(sizeof(Light));
    //             new_light = new_Light_with_ID(new_light, numbers[0]);
    //         } else {
    //             new_light = get_Light_by_ID(root_Light, numbers[0]);
    //         }
    //     }
    //     j = 1;
    //     while (j<MAX_NEIGHBORS+1) {
    //         printf("\tj:%d\n", j);
    //         new_light->neighbors_IDs[j-1] = numbers[j];
    //         printf("\t\tnumbers[%d]=%d\n", j, numbers[j]);
    //         if (numbers[j]>0) {
    //             printf("\t\tneighbor[%d]=%d\n\t\tsetting new...\n", j-1, numbers[j]);
    //             new_light->neighbors[j-1] = new_Light_with_ID(root_Light, numbers[j]); // no need to check if NULL
    //             printf("\t\tnumber found=%d\n", numbers[j]);
    //             join_Lights(new_light, new_light->neighbors[j-1]);
    //             // new_light->neighbors[j-1] = get_Light_by_ID(root_Light, numbers[j]);
    //             // if (new_light->neighbors[j-1] == NULL) {
    //             //     join_Lights(new_light, new_Light_with_ID(root_Light, numbers[j]));
    //             //     printf("\t\tcreated and joined ID %d\n", numbers[j]);
    //             // }
    //         }
    //         j++;
    //     }

    //     // int j = 0;
    //     // token = strtok(NULL, ",-");
    //     // while (token != NULL) {
    //     //     new_light->neighbors_IDs[j] = atoi(token);
    //     //     token = strtok(NULL, ",-");
    //     //     if (DEEP_INI_DEBUG) { printf("\t\tneighbors_ID[%d]=%d...\n", j, new_light->neighbors_IDs[j]); }
    //     //     j++;
    //     // }
    //     // while (j<MAX_NEIGHBORS) {
    //     //     light_list[i]->neighbors_IDs[j] = -1;
    //     //     if (DEEP_INI_DEBUG) { printf("\t\tneighbors_ID[%d] empty: set to %d\n", j, light_list[i]->neighbors_IDs[j]); }
    //     //     j++;
    //     // }
    // }
    // // Light** light_list = malloc(sizeof(Light*) * num_lines);
    // // Light* Light_0 = NULL;
    // // for (int i=0; i<num_lines; i++) {
    // //     if (DEEP_INI_DEBUG) { printf("i:%d\n", i); }
    // //     light_list[i] = malloc(sizeof(Light));
    // //     if (i==0) {
    // //         Light_0 = light_list[0];
    // //         if (DEEP_INI_DEBUG) { printf("\tnode is root!\n"); }
    // //     } else {
    // //         light_list[i]->prev = get_last_Light(Light_0);
    // //         if (DEEP_INI_DEBUG) { printf("\tprev established...\n"); }
    // //     }
    // //     light_list[i]->next = NULL;
    // //     if (DEEP_INI_DEBUG) { printf("\tnext initialized...\n"); }
    // //     for (int j=0; j<MAX_NEIGHBORS; j++) {
    // //         light_list[i]->neighbors[j] = NULL;
    // //         if (DEEP_INI_DEBUG) { printf("\t\tneighbor[%d] initialized...\n", j); }
    // //     }
    // //     char* token = strtok(ID_lines[i], "-,");
    // //     if (DEEP_INI_DEBUG) { printf("\tID '%s' read...\n", token); }
    // //     light_list[i]->ID = atoi(token);
    // //     if (DEEP_INI_DEBUG) { printf("\tID '%d' parsed...\n", light_list[i]->ID); }
    // //     int j = 0;
    // //     token = strtok(NULL, ",-");
    // //     while (token != NULL) {
    // //         light_list[i]->neighbors_IDs[j] = atoi(token);
    // //         token = strtok(NULL, ",-");
    // //         if (DEEP_INI_DEBUG) { printf("\t\tneighbors_ID[%d]=%d...\n", j, light_list[i]->neighbors_IDs[j]); }
    // //         j++;
    // //     }
    // //     while (j<MAX_NEIGHBORS) {
    // //         light_list[i]->neighbors_IDs[j] = -1;
    // //         if (DEEP_INI_DEBUG) { printf("\t\tneighbors_ID[%d] empty: set to %d\n", j, light_list[i]->neighbors_IDs[j]); }
    // //         j++;
    // //     }
    // // }

    // make_all_connections(root_Light, root_Light, 0);

    // printf("highest_ID=%d\n", highest_ID); // DEBUG
    for (int i=0; i<num_lines; i++) {
        // printf("%d='%s'\n", i, ID_lines[i]); // DEBUG
        free(ID_lines[i]);
        // printf("ID_lines[%d] freed.\n", i); // DEBUG
    }
    free(ID_lines);
}